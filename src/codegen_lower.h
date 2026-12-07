#pragma once

#include "ast.h"
#include "rtti.h"
#include "semantic.h"
#include "sig_types.h"

#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Value.h>

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace at {

struct LowerConfig {
    std::string moduleName = "at_module";
    std::string modulePrefix;
    bool optimize = false;
    std::string targetTriple;
};

struct LoweredResult {
    std::unique_ptr<llvm::Module> module;
    std::string mainSymbol;
    std::vector<std::string> exportedSymbols;
};

class CodeGenLower {
public:
    CodeGenLower(llvm::LLVMContext& ctx, const LowerConfig& cfg);
    ~CodeGenLower();

    std::unique_ptr<LoweredResult> lower(const AstPtr& root,
                                         SemanticAnalyzer& sem,
                                         bool isMainModule = false,
                                         const std::vector<std::string>& initFuncs = {},
                                         const std::string& initFuncName = "");

    llvm::IRBuilder<>& builder() { return builder_; }
    llvm::LLVMContext& context() { return context_; }

    void declareRuntimeOps(bool isMainModule = false);

    void setSignatures(std::vector<BinSigDecl> sigs) { sigs_ = std::move(sigs); }

    // Register an imported function's return type (from .at.sigs of imported module).
    // Used by the external-call fallback to generate correct call signatures.
    void setImportedFunctionReturnType(const std::string& name, const BinSigType& retType) {
        importedFunctionReturnTypes_[name] = retType;
    }

    // Convert a BinSigType to an LLVM type for call signature generation.
    llvm::Type* llvmTypeForBinSigType(const BinSigType& bt);

    void resetModuleState();

    std::string mangleName(const std::string& name) const {
        if (publicGlobals_.count(name)) return name;
        if (!modulePrefix_.empty()) return modulePrefix_ + "_" + name;
        return name;
    }

    void addPublicGlobal(const std::string& name) { publicGlobals_.insert(name); }

    void pushScope();
    void popScope();
    void setNamedValue(const std::string& name, llvm::Value* val);
    llvm::Value* getNamedValue(const std::string& name) const;

    void registerImportedModule(const std::string& varName, const std::string& modName) {
        importedModules_[varName] = modName;
    }

    void addImportedModuleExports(const std::string& modName,
                                   const std::vector<std::string>& fnNames);

    llvm::GlobalVariable* getOrCreateModuleDescriptor(const std::string& modName);

    const std::map<std::string, std::string>& importedModules() const {
        return importedModules_;
    }

    const std::map<std::string, std::vector<std::string>>& importedModuleExports() const {
        return importedModuleExports_;
    }

private:
    llvm::LLVMContext& context_;
    llvm::IRBuilder<> builder_;
    LowerConfig cfg_;

    std::unique_ptr<llvm::Module> module_;
    std::unique_ptr<RttiManager> rtti_;

    std::vector<std::map<std::string, llvm::Value*>> scopeStack_;
    std::map<std::string, llvm::Value*> namedValues_;

    std::map<std::string, llvm::Function*> functions_;
    std::map<std::string, llvm::StructType*> classStructTypes_;
    std::map<std::string, std::vector<std::string>> classFieldNames_;
    std::map<std::string, llvm::Function*> templateFunctions_;
    std::map<std::string, std::pair<std::vector<std::string>, unsigned>> templateShapes_;
    std::set<std::string> publicGlobals_;
    std::map<std::string, std::string> importedModules_;
    std::map<std::string, std::vector<std::string>> importedModuleExports_;
    std::map<std::string, llvm::GlobalVariable*> moduleDescriptorGlobals_;
    std::map<std::string, uint64_t> pinnedAddrs_;
    std::map<std::string, uint32_t> closureCaptureCount_;
    std::map<std::string, uint32_t> closureUserParamCount_;
    std::map<std::string, uint32_t> capturedVarOffsets_;
    // Maps boxed variable name -> LLVM type of the heap cell. Needed because
    // LLVM 17 uses opaque pointers, so we cannot retrieve the pointee type
    // from a pointer value at codegen time.
    std::map<std::string, llvm::Type*> boxedVarTypes_;

    // Maps variant variable name -> variant member type info.
    // Needed to know tag indices and member types for variant construction/read.
    struct VariantVarInfo {
        std::vector<llvm::Type*> memberLlvmTypes;  // LLVM type of each member
        std::vector<std::string> memberNames;      // member names
        std::vector<uint8_t> memberIsUnit;         // 1 if unit member (no payload), 0 otherwise
    };
    std::map<std::string, VariantVarInfo> variantVarTypes_;

    // Extract variant member info from a '%{ ... }' type AST node and
    // populate variantVarTypes_[varName]. Returns true if the type is a variant.
    bool registerVariantVar(const std::string& varName, const AstPtr& typeNode);

    // Box a variable for closure capture. If the variable is already boxed
    // (captured by a previous closure), reuse its existing heap cell so that
    // multiple closures share the same captured cell (capture-by-reference).
    // Returns the cell address (i64) suitable for storage in freeVarValues.
    llvm::Value* boxVariableForCapture(const std::string& name);

    // Maps imported function name -> its return type (from .at.sigs of imported module).
    // Used in the external-call fallback path to generate correct call signatures
    // for functions returning void, double, or pointers instead of always i64.
    std::map<std::string, BinSigType> importedFunctionReturnTypes_;

    // Tracks the return type of `main` for the interpreter JIT path.
    // Set during lowering based on the last expression's type.
    // Used by callJitSymbol() to interpret the return value correctly.
    llvm::Type* mainReturnType_ = nullptr;

    llvm::Type* mainReturnType() const { return mainReturnType_; }

    std::vector<BinSigDecl> sigs_;

    std::vector<llvm::BasicBlock*> breakStack_;
    std::vector<llvm::BasicBlock*> continueStack_;

    llvm::Function* currentFunction_ = nullptr;
    std::string modulePrefix_;
    SemanticAnalyzer* sem_ = nullptr;

    llvm::AllocaInst* createEntryBlockAlloca(llvm::Function* function,
                                             const std::string& varName,
                                             llvm::Type* type);
    llvm::Type* llvmTypeForAst(const AstPtr& typeNode);
    llvm::Constant* getRttiForType(const AstPtr& typeNode);

    llvm::Value* lowerExpr(const AstPtr& node);
    void lowerStmt(const AstPtr& node);

    llvm::Function* emitTemplateMetaFunc(const std::string& name, const AstPtr& tmplNode);
    llvm::Function* emitFunction(const std::string& name, const AstPtr& funcExpr);
    llvm::Function* emitClass(const std::string& name, const AstPtr& classNode);
    llvm::Value* emitClosure(const std::string& fname, const AstPtr& funcExpr,
                              const std::vector<std::string>& capturedNames,
                              const std::vector<llvm::Value*>& capturedValues);

    llvm::GlobalVariable* emitModuleDescriptor(const std::string& modName,
                                                const std::vector<std::string>& fnNames);

    bool isDecimalType(const AstPtr& node) const;
    bool hasDecimalLiteral(const AstPtr& node) const;

    void collectStmts(const AstPtr& node, std::vector<AstPtr>& out);

    static AstPtr findChild(const AstPtr& node, const std::string& kind) {
        if (!node) return nullptr;
        for (const auto& c : node->children) {
            if (c && c->kind == kind) return c;
        }
        return nullptr;
    }
    static AstPtr findNodeRecursive(const AstPtr& node, const std::string& kind) {
        if (!node) return nullptr;
        if (node->kind == kind) return node;
        for (const auto& c : node->children) {
            if (auto r = findNodeRecursive(c, kind)) return r;
        }
        return nullptr;
    }

    static void collectFreeVarCandidatesCodegen(const AstPtr& node,
                                                 std::vector<std::string>& names) {
        if (!node) return;
        if (node->kind == "IDENTIFIER") {
            names.push_back(node->text);
            return;
        }
        if (node->kind == "expr" && !node->children.empty() &&
            node->children[0] && node->children[0]->text == "@") return;
        if (node->kind == "anonymous_template") return;
        if (node->kind == "func_arg_declare_list") return;
        for (const auto& c : node->children) {
            collectFreeVarCandidatesCodegen(c, names);
        }
    }
};

} // namespace at
