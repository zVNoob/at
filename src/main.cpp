#include "codegen.h"
#include "interpreter.h"
#include "parser.h"
#include "semantic.h"
#include "sig_bridge.h"
#include "incremental_builder.h"
#include "elf_reader.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <map>
#include <functional>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#include <cstring>

namespace {
void dump(const at::AstPtr& node, int indent = 0) {
    if (!node) return;
    for (int i = 0; i < indent; ++i) std::cout << "  ";
    std::cout << node->kind;
    if (!node->text.empty()) std::cout << " [" << node->text << "]";
    std::cout << "\n";
    for (const auto& c : node->children) dump(c, indent + 1);
}

// Compile an imported .at file in-process (no subprocess, no shell injection).
// If outAst is non-null, the parsed AST is returned for recursive import scanning.
bool compileImportedModule(const std::string& path, const std::string& outputPath,
                          const std::string& initFuncName, const std::string& modName,
                          at::AstPtr* outAst = nullptr) {
    std::ifstream f(path);
    if (!f) {
        std::cerr << "Warning: cannot open imported module: " << path << "\n";
        return false;
    }
    std::string input((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());

    at::AstPtr ast = at::parseSource(input);
    if (!ast) {
        std::cerr << "Warning: parse failed for imported module: " << path << "\n";
        return false;
    }

    at::SemanticAnalyzer sem;
    sem.analyze(ast);
    if (!sem.errors().empty()) {
        std::cerr << "Warning: semantic errors in imported module: " << path << "\n";
        for (const auto& e : sem.errors()) {
            std::cerr << "  " << e.message << "\n";
        }
        return false;
    }

    at::CodeGen cg;
    cg.setSignatures(at::declsFromScope(*sem.globalScope()));
    if (!cg.compile(ast, outputPath, false, {}, initFuncName, modName)) {
        std::cerr << "Warning: codegen failed for imported module: " << path << "\n";
        return false;
    }

    if (outAst) *outAst = ast;
    return true;
}

// Run cc linker via fork+execvp (no shell injection).
bool linkExecutable(const std::vector<std::string>& objFiles,
                    const std::string& outputPath) {
    pid_t pid = fork();
    if (pid < 0) {
        std::cerr << "linking failed: fork error\n";
        return false;
    }
    if (pid == 0) {
        // Child process
        std::vector<char*> args;
        args.push_back(const_cast<char*>("cc"));
        args.push_back(const_cast<char*>("-no-pie"));
        for (const auto& o : objFiles) {
            args.push_back(const_cast<char*>(o.c_str()));
        }
        args.push_back(const_cast<char*>("src/at_runtime.cpp"));
        args.push_back(const_cast<char*>("-o"));
        args.push_back(const_cast<char*>(outputPath.c_str()));
        args.push_back(nullptr);

        execvp("cc", args.data());
        _exit(127);
    }

    // Parent process
    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return true;
    }
    std::cerr << "linking failed (exit " << WEXITSTATUS(status) << ")\n";
    return false;
}

bool linkSharedLib(const std::string& objFile, const std::string& outputPath) {
    pid_t pid = fork();
    if (pid < 0) {
        std::cerr << "linking failed: fork error\n";
        return false;
    }
    if (pid == 0) {
        std::vector<char*> args;
        args.push_back(const_cast<char*>("cc"));
        args.push_back(const_cast<char*>("-shared"));
        args.push_back(const_cast<char*>(objFile.c_str()));
        args.push_back(const_cast<char*>("-o"));
        args.push_back(const_cast<char*>(outputPath.c_str()));
        args.push_back(nullptr);

        execvp("cc", args.data());
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return true;
    }
    std::cerr << "linking failed (exit " << WEXITSTATUS(status) << ")\n";
    return false;
}
}

int main(int argc, char** argv) {
    std::string input;
    std::string inputFile;
    std::string outputFile;
    std::string buildDir;
    bool compileMode = false;
    bool emitObj = false;
    bool emitMain = true;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--compile" || arg == "-c") {
            compileMode = true;
        } else if (arg == "--emit-obj") {
            compileMode = true;
            emitObj = true;
        } else if (arg == "--no-main") {
            emitMain = false;
        } else if (arg == "-B" && i + 1 < argc) {
            buildDir = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (arg.substr(0, 3) == "-o=") {
            outputFile = arg.substr(3);
        } else if (inputFile.empty()) {
            inputFile = arg;
        }
    }

    if (!inputFile.empty()) {
        std::ifstream f(inputFile);
        input.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    } else {
        input = R"(
x : \`0\` = 42;
y : \`0\` = x + 1;
)";
    }

    at::AstPtr ast = at::parseSource(input);
    if (!ast) {
        std::cerr << "parse failed\n";
        return 1;
    }

    dump(ast);

    at::SemanticAnalyzer sem;
    sem.analyze(ast);
    std::cout << "Semantic errors: " << sem.errors().size() << "\n";
    for (const auto& e : sem.errors()) {
        std::cout << "  " << e.message << "\n";
    }

    if (!sem.errors().empty() && compileMode) return 1;

    // Create build directory if specified
    if (!buildDir.empty()) {
        std::filesystem::create_directories(buildDir);
    }

    // Scan AST for 'import 'file.at'' statements and compile imported .at files to .o
    std::vector<std::string> importedObjFiles;
    std::vector<std::string> importedInitFuncs;
    std::map<std::string, std::string> importedModules;
    at::IncrementalBuilder builder;
// Circular import detection: track modules currently being compiled.
std::set<std::string> compilingModules;
bool circularImportDetected = false;

        std::function<void(const at::AstPtr&)> scanImports = [&](const at::AstPtr& node) {
        if (!node) return;

        // Bare import statement: 'file.o' or 'file.so' (import object module for linking)
        // AST: stmt > expr > IMPORT ['path']
        if (node->kind == "stmt" && node->children.size() >= 1 &&
            node->children[0] && node->children[0]->kind == "expr" &&
            node->children[0]->children.size() == 1 &&
            node->children[0]->children[0] && node->children[0]->children[0]->kind == "IMPORT") {
            std::string path = node->children[0]->children[0]->text;
            if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
                path = path.substr(1, path.size() - 2);
            }
            if (path.rfind(".o") == path.size() - 2 || path.rfind(".so") == path.size() - 3) {
                importedObjFiles.push_back(path);
                sem.importModule(path, sem.globalScope());
                std::cout << "Imported object module: " << path << "\n";
            }
            return;
        }

        // Declaration: IDENTIFIER : import 'file'
        // AST: stmt > IDENTIFIER > declare(CHAR(58)) > expr > IMPORT
        if (node->kind == "stmt" && node->children.size() >= 3 &&
            node->children[0] && node->children[0]->kind == "IDENTIFIER" &&
            node->children[1] && node->children[1]->kind == "declare" &&
            node->children[2] && node->children[2]->kind == "expr" &&
            node->children[2]->children.size() == 1 &&
            node->children[2]->children[0] && node->children[2]->children[0]->kind == "IMPORT") {
            std::string varName = node->children[0]->text;
            std::string path = node->children[2]->children[0]->text;
            if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
                path = path.substr(1, path.size() - 2);
            }
            if (path.rfind(".at") == path.size() - 3) {
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);
                importedModules[varName] = modName;

                if (compilingModules.count(path)) {
                    std::cerr << "Error: circular import detected: " << path << "\n";
                    circularImportDetected = true;
                    return;
                }

                std::string importedObj = buildDir.empty() ? ("/tmp/" + modName + ".o") : (buildDir + "/" + modName + ".o");
                builder.addFile(path, importedObj);
                builder.addDependency(importedObj, path);

                if (!builder.needsRecompile(path, importedObj)) {
                    importedObjFiles.push_back(importedObj);
                    importedInitFuncs.push_back(modName + "_main");
                    std::cout << "Imported module (cached): " << modName << " from " << path << "\n";
                    return;
                }

                compilingModules.insert(path);

                at::AstPtr importedAst;
                if (compileImportedModule(path, importedObj, modName + "_main", modName, &importedAst)) {
                    builder.markCompiled(path, importedObj);
                    importedObjFiles.push_back(importedObj);
                    importedInitFuncs.push_back(modName + "_main");
                    std::cout << "Imported module: " << modName << " from " << path << "\n";
                    if (importedAst) scanImports(importedAst);
                } else {
                    std::cerr << "Warning: failed to compile imported module: " << path << "\n";
                }
                compilingModules.erase(path);
            }
            else if (path.rfind(".o") == path.size() - 2 || path.rfind(".so") == path.size() - 3) {
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);

                at::ElfReader reader;
                if (reader.open(path)) {
                    auto syms = reader.symbols();
                    std::string requiredSym = modName + "_main";
                    bool found = false;
                    for (const auto& s : syms) {
                        if (s.name == requiredSym) { found = true; break; }
                    }
                    reader.close();
                    if (!found) {
                        std::cerr << "Error: imported module '" << path
                                  << "' does not export '" << requiredSym << "'\n";
                        std::cerr << "  Every imported module must define a '" << requiredSym << "' symbol\n";
                        return;
                    }
                }

                importedObjFiles.push_back(path);
                importedInitFuncs.push_back(modName + "_main");
                importedModules[varName] = modName;
                sem.importModule(path, sem.globalScope());
                std::cout << "Imported object module: " << path << "\n";
            }
            return;
        }

        if (node->kind == "stmt" && node->children.size() >= 3 &&
            node->children[0] && node->children[0]->kind == "expr" &&
            node->children[0]->children.size() >= 1 &&
            node->children[0]->children[0] && node->children[0]->children[0]->kind == "IDENTIFIER" &&
            node->children[1] && node->children[1]->kind == "CHAR(61)" &&
            node->children[2] && node->children[2]->kind == "expr" &&
            node->children[2]->children.size() == 1 &&
            node->children[2]->children[0] && node->children[2]->children[0]->kind == "IMPORT") {
            std::string varName = node->children[0]->children[0]->text;
            std::string path = node->children[2]->children[0]->text;
            if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
                path = path.substr(1, path.size() - 2);
            }
            if (path.rfind(".at") == path.size() - 3) {
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);
                importedModules[varName] = modName;

                if (compilingModules.count(path)) {
                    std::cerr << "Error: circular import detected: " << path << "\n";
                    circularImportDetected = true;
                    return;
                }

                std::string importedObj = buildDir.empty() ? ("/tmp/" + modName + ".o") : (buildDir + "/" + modName + ".o");
                builder.addFile(path, importedObj);
                builder.addDependency(importedObj, path);

                if (!builder.needsRecompile(path, importedObj)) {
                    importedObjFiles.push_back(importedObj);
                    importedInitFuncs.push_back(modName + "_main");
                    std::cout << "Imported module (cached): " << modName << " from " << path << "\n";
                    return;
                }

                compilingModules.insert(path);

                at::AstPtr importedAst;
                if (compileImportedModule(path, importedObj, modName + "_main", modName, &importedAst)) {
                    builder.markCompiled(path, importedObj);
                    importedObjFiles.push_back(importedObj);
                    importedInitFuncs.push_back(modName + "_main");
                    std::cout << "Imported module: " << modName << " from " << path << "\n";
                    if (importedAst) scanImports(importedAst);
                } else {
                    std::cerr << "Warning: failed to compile imported module: " << path << "\n";
                }
                compilingModules.erase(path);
            }
            else if (path.rfind(".o") == path.size() - 2 || path.rfind(".so") == path.size() - 3) {
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);

                at::ElfReader reader;
                if (reader.open(path)) {
                    auto syms = reader.symbols();
                    std::string requiredSym = modName + "_main";
                    bool found = false;
                    for (const auto& s : syms) {
                        if (s.name == requiredSym) { found = true; break; }
                    }
                    reader.close();
                    if (!found) {
                        std::cerr << "Error: imported module '" << path
                                  << "' does not export '" << requiredSym << "'\n";
                        std::cerr << "  Every imported module must define a '" << requiredSym << "' symbol\n";
                        return;
                    }
                }

                importedObjFiles.push_back(path);
                importedInitFuncs.push_back(modName + "_main");
                importedModules[varName] = modName;
                sem.importModule(path, sem.globalScope());
                std::cout << "Imported object module: " << path << "\n";
            }
            return;
        }

        for (const auto& c : node->children) scanImports(c);
    };
    scanImports(ast);

    // Deduplicate imported object files and init functions so diamond imports
    // (left -> leaf, right -> leaf) don't pass leaf.o to the linker twice,
    // which would cause multiple-definition errors for leaf's exported symbols.
    // The same modName always maps to the same importedObj path, so deduping by
    // obj path keeps importedObjFiles and importedInitFuncs in sync.
    {
        std::set<std::string> seenObjs;
        std::vector<std::string> dedupedObjs;
        std::vector<std::string> dedupedInitFuncs;
        for (size_t i = 0; i < importedObjFiles.size(); ++i) {
            if (seenObjs.insert(importedObjFiles[i]).second) {
                dedupedObjs.push_back(importedObjFiles[i]);
                dedupedInitFuncs.push_back(importedInitFuncs[i]);
            }
        }
        importedObjFiles = std::move(dedupedObjs);
        importedInitFuncs = std::move(dedupedInitFuncs);
    }

    if (circularImportDetected) {
        std::cerr << "Compilation aborted due to circular imports\n";
        return 1;
    }

    if (compileMode) {
        std::string baseName = inputFile;
        size_t slash = baseName.find_last_of("/\\");
        if (slash != std::string::npos) baseName = baseName.substr(slash + 1);
        size_t dot = baseName.find_last_of('.');
        if (dot != std::string::npos) baseName = baseName.substr(0, dot);

        bool isSharedLib = !outputFile.empty() && outputFile.rfind(".so") == outputFile.size() - 3;

        std::string objFile;
        std::string outFile;

        if (emitObj) {
            objFile = outputFile.empty() ? (baseName + ".o") : outputFile;
            if (!buildDir.empty() && outputFile.empty()) {
                objFile = buildDir + "/" + baseName + ".o";
            } else if (!buildDir.empty() && !outputFile.empty()) {
                objFile = buildDir + "/" + outputFile;
            }
            outFile = "";
        } else if (isSharedLib) {
            objFile = baseName + ".o";
            if (!buildDir.empty()) objFile = buildDir + "/" + objFile;
            outFile = outputFile.empty() ? (baseName + ".so") : outputFile;
        } else {
            outFile = outputFile.empty() ? baseName : outputFile;
            objFile = buildDir.empty() ? (outFile + ".o") : (buildDir + "/" + outFile + ".o");
        }

        // Check if main needs recompilation
        if (builder.needsRecompile(inputFile, objFile)) {
            at::CodeGen cg;
            cg.setSignatures(at::declsFromScope(*sem.globalScope()));
            // Register all imported modules for member access (io.println, etc.)
            for (const auto& [varName, modName] : importedModules) {
                cg.registerImportedModule(varName, modName);
            }
            if (!cg.compile(ast, objFile, emitMain, importedInitFuncs, "", baseName)) {
                std::cerr << "codegen failed\n";
                return 1;
            }
            builder.markCompiled(inputFile, objFile);
            std::cout << "compiled to " << objFile << "\n";
        } else {
            std::cout << "cached: " << objFile << "\n";
        }

        if (!emitObj) {
            if (isSharedLib) {
                if (!linkSharedLib(objFile, outFile)) {
                    return 1;
                }
                std::cout << "linked shared library to " << outFile << "\n";
            } else {
                // Link imported modules first (their constructors run before main),
                // then main module, then runtime support
                std::vector<std::string> allObjs = importedObjFiles; allObjs.push_back(objFile); if (!linkExecutable(allObjs, outFile)) {
                    return 1;
                }
                std::cout << "linked to " << outFile << "\n";
            }
        }
    } else {
        at::Interpreter interp;
        at::Value result = interp.run(ast);
        std::cout << "Interpreter result: ";
        if (result.kind == at::Value::Kind::Int) std::cout << "int:" << result.intValue.toString();
        else if (result.kind == at::Value::Kind::Decimal) std::cout << "dec:" << result.decimalValue;
        else if (result.kind == at::Value::Kind::String) std::cout << "str:" << result.stringValue;
        else if (result.kind == at::Value::Kind::Bool) std::cout << "bool:" << (result.boolValue ? "true" : "false");
        else if (result.kind == at::Value::Kind::Object) std::cout << "obj:" << result.objectValue->size();
        else if (result.kind == at::Value::Kind::Function) std::cout << "fn";
        else std::cout << "null/void";
        std::cout << "\n";
    }
    return 0;
}
