#include "codegen_lower.h"

#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/Support/Host.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/MC/TargetRegistry.h>

#include <iostream>
#include <algorithm>
#include <functional>

#include "../std_modules/at_sigs.h"

namespace at {

CodeGenLower::CodeGenLower(llvm::LLVMContext& ctx, const LowerConfig& cfg)
    : context_(ctx), builder_(context_), cfg_(cfg), rtti_(nullptr) {
    llvm::InitializeNativeTarget();
    llvm::InitializeNativeTargetAsmPrinter();
}

CodeGenLower::~CodeGenLower() = default;

void CodeGenLower::resetModuleState() {
    // Clear all per-module state so CodeGenLower can be safely reused across
    // module compilations (e.g. imported modules then main module).
    // This prevents LLVM object pointers from leaking between modules.

    classStructTypes_.clear();
    classFieldNames_.clear();
    functions_.clear();
    templateFunctions_.clear();
    templateShapes_.clear();
    moduleDescriptorGlobals_.clear();
    publicGlobals_.clear();
    namedValues_.clear();
    scopeStack_.clear();
    breakStack_.clear();
    continueStack_.clear();
    pinnedAddrs_.clear();
    closureCaptureCount_.clear();
    closureUserParamCount_.clear();
    capturedVarOffsets_.clear();
    currentFunction_ = nullptr;

    // module_ and rtti_ are recreated in lower()
}

// Collect IDENTIFIER names from a subtree for closure free-variable detection.
// Skips nested scopes (they have their own bindings) and nested function
// literals/templates. Returns names that may be free variables of the current
// function literal.
static void collectFreeVarCandidatesCodegen(const AstPtr& node,
                                             std::vector<std::string>& names) {
    if (!node) return;
    if (node->kind == "IDENTIFIER") {
        names.push_back(node->text);
        return;
    }
    // Don't descend into nested function literals (@(...) { ... }).
    if (node->kind == "expr" && !node->children.empty() &&
        node->children[0] && node->children[0]->text == "@") return;
    // Don't descend into nested templates.
    if (node->kind == "anonymous_template") return;
    // Don't descend into parameter declarations.
    if (node->kind == "func_arg_declare_list") return;
    // For scope nodes, descend into their children (not skip them).
    for (const auto& c : node->children) {
        collectFreeVarCandidatesCodegen(c, names);
    }
}

llvm::AllocaInst* CodeGenLower::createEntryBlockAlloca(llvm::Function* function,
                                                       const std::string& varName,
                                                       llvm::Type* type) {
    llvm::IRBuilder<> tmpBuilder(&function->getEntryBlock(),
                                 function->getEntryBlock().begin());
    return tmpBuilder.CreateAlloca(type, nullptr, varName);
}

void CodeGenLower::declareRuntimeOps(bool isMainModule) {
    llvm::FunctionType* mallocType = llvm::FunctionType::get(
        builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
    module_->getOrInsertFunction("at_malloc", mallocType);

    // Global to hold the last expression value (for interpreter compatibility)
    // ExternalLinkage for main module so getGlobalVariable can find it;
    // omitted for imported modules to avoid duplicate symbols.
    if (isMainModule) {
        new llvm::GlobalVariable(
            *module_, builder_.getInt64Ty(), false,
            llvm::GlobalValue::ExternalLinkage,
            llvm::ConstantInt::get(module_->getContext(), llvm::APInt(64, 0)),
            "__at_last_value");
    }

    llvm::FunctionType* freeType = llvm::FunctionType::get(
        builder_.getVoidTy(), {builder_.getPtrTy()}, false);
    module_->getOrInsertFunction("at_free", freeType);

    llvm::FunctionType* printIntType = llvm::FunctionType::get(
        builder_.getVoidTy(), {builder_.getInt64Ty()}, false);
    module_->getOrInsertFunction("at_print_int", printIntType);

    llvm::FunctionType* printDecType = llvm::FunctionType::get(
        builder_.getVoidTy(), {builder_.getDoubleTy()}, false);
    module_->getOrInsertFunction("at_print_decimal", printDecType);

    llvm::FunctionType* printStrType = llvm::FunctionType::get(
        builder_.getVoidTy(), {builder_.getInt8PtrTy()}, false);
    module_->getOrInsertFunction("at_print_str", printStrType);
}

void CodeGenLower::pushScope() {
    scopeStack_.push_back(std::move(namedValues_));
    namedValues_.clear();
}

void CodeGenLower::popScope() {
    namedValues_ = std::move(scopeStack_.back());
    scopeStack_.pop_back();
}

void CodeGenLower::setNamedValue(const std::string& name, llvm::Value* val) {
    namedValues_[name] = val;
}

llvm::Value* CodeGenLower::getNamedValue(const std::string& name) const {
    auto it = namedValues_.find(name);
    if (it != namedValues_.end()) return it->second;
    return nullptr;
}

void CodeGenLower::collectStmts(const AstPtr& node, std::vector<AstPtr>& out) {
    if (!node) return;
    if (node->kind == "stmt") {
        out.push_back(node);
        return;
    }
    for (const auto& c : node->children) collectStmts(c, out);
}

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

std::unique_ptr<LoweredResult> CodeGenLower::lower(const AstPtr& root,
                                                    SemanticAnalyzer& sem,
                                                    bool isMainModule,
                                                    const std::vector<std::string>& initFuncs,
                                                    const std::string& initFuncName) {
    sem_ = &sem;
    resetModuleState();
    module_ = std::make_unique<llvm::Module>(cfg_.moduleName, context_);
    templateShapes_.clear();
    rtti_ = std::make_unique<RttiManager>(module_.get());
    declareRuntimeOps(isMainModule);

    std::vector<AstPtr> allStmts;
    collectStmts(root, allStmts);

    // First pass: emit classes
    for (const auto& s : allStmts) {
        if (s->children.size() >= 3 &&
            s->children[0] && s->children[0]->kind == "IDENTIFIER" &&
            s->children[1] && (s->children[1]->kind == "ALIAS_PUBLIC" || s->children[1]->kind == "ALIAS_PRIVATE")) {
            AstPtr classNode = findNodeRecursive(s, "class");
            if (classNode) {
                std::string className = s->children[0]->text;
                if (!classStructTypes_.count(className)) {
                    emitClass(className, classNode);
                }
            }
        }
    }

    // Second pass: emit template meta-functions
    for (const auto& s : allStmts) {
        if (s->children.size() >= 3 &&
            s->children[0] && s->children[0]->kind == "IDENTIFIER" &&
            s->children[1] && (s->children[1]->kind == "ALIAS_PUBLIC" || s->children[1]->kind == "ALIAS_PRIVATE")) {
            AstPtr tmplNode = findNodeRecursive(s, "anonymous_template");
            if (tmplNode) {
                std::string funcName = s->children[0]->text;
                if (!templateFunctions_.count(funcName)) {
                    emitTemplateMetaFunc(funcName, tmplNode);
                }
            }
        }
    }

    llvm::BasicBlock* savedBB = builder_.GetInsertBlock();

    // Derive <modname>_main symbol name from module name.
    std::string modMainName = cfg_.moduleName + "_main";

    if (isMainModule) {
        // First: emit <modname>_main containing all top-level statements.
        llvm::FunctionType* modMainType = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* modMainFn = llvm::Function::Create(modMainType, llvm::Function::ExternalLinkage, modMainName, module_.get());
        llvm::BasicBlock* modMainEntry = llvm::BasicBlock::Create(context_, "entry", modMainFn);
        builder_.SetInsertPoint(modMainEntry);
        currentFunction_ = modMainFn;

        for (const auto& c : root->children) {
            if (c && c->kind == "scope") {
                for (const auto& s : c->children) {
                    lowerStmt(s);
                }
            }
        }
        if (!builder_.GetInsertBlock()->getTerminator()) {
            if (auto* gv = module_->getGlobalVariable("__at_last_value")) {
                builder_.CreateRet(builder_.CreateLoad(builder_.getInt64Ty(), gv, "lastval"));
            } else {
                builder_.CreateRet(builder_.getInt64(0));
            }
        }
        currentFunction_ = nullptr;

        // Second: emit main() trampoline that calls imported module mains,
        // then calls <modname>_main and returns.
        llvm::FunctionType* mainType = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* mainFn = llvm::Function::Create(mainType, llvm::Function::ExternalLinkage, "main", module_.get());
        llvm::BasicBlock* mainEntry = llvm::BasicBlock::Create(context_, "entry", mainFn);
        builder_.SetInsertPoint(mainEntry);
        currentFunction_ = mainFn;

        // Do NOT call imported <modname>_main functions here. Imported modules
        // are initialized on-demand when their variable declarations execute
        // <modname>_main() to obtain the module object. Calling them again from
        // main() would execute top-level statements twice.
        (void)initFuncs;

        builder_.CreateRet(builder_.CreateCall(modMainFn, {}, modMainName + "_call"));
        currentFunction_ = nullptr;
    } else {
        currentFunction_ = nullptr;

        // Non-main module: emit <modname>_main with an init-once guard.
        // The first call runs the module body and caches the module object
        // pointer; subsequent calls return the cached pointer without
        // re-executing top-level statements. This prevents double
        // initialization in diamond import graphs (left->leaf, right->leaf).
        llvm::FunctionType* modMainType = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* modMainFn = llvm::Function::Create(modMainType, llvm::Function::ExternalLinkage, initFuncName, module_.get());

        // Module-level init-once state (internal linkage, unique per module).
        llvm::GlobalVariable* initFlag = new llvm::GlobalVariable(
            *module_, builder_.getInt1Ty(), false,
            llvm::GlobalValue::InternalLinkage,
            builder_.getInt1(false), modMainName + "_init_flag");
        llvm::GlobalVariable* initCache = new llvm::GlobalVariable(
            *module_, builder_.getInt64Ty(), false,
            llvm::GlobalValue::InternalLinkage,
            builder_.getInt64(0), modMainName + "_init_cache");

        llvm::BasicBlock* entryBB = llvm::BasicBlock::Create(context_, "entry", modMainFn);
        llvm::BasicBlock* initBB = llvm::BasicBlock::Create(context_, "init", modMainFn);
        llvm::BasicBlock* cachedBB = llvm::BasicBlock::Create(context_, "cached", modMainFn);

        builder_.SetInsertPoint(entryBB);
        currentFunction_ = modMainFn;

        llvm::Value* done = builder_.CreateLoad(builder_.getInt1Ty(), initFlag, "init_done");
        builder_.CreateCondBr(done, cachedBB, initBB);

        // ---- init block: run the module body once ----
        builder_.SetInsertPoint(initBB);
        for (const auto& c : root->children) {
            if (c && c->kind == "scope") {
                for (const auto& s : c->children) {
                    lowerStmt(s);
                }
            }
        }
        // Cache the module object pointer and mark initialized.
        llvm::Value* modPtr;
        if (auto* gv = module_->getGlobalVariable("__at_last_value")) {
            modPtr = builder_.CreateLoad(builder_.getInt64Ty(), gv, "lastval");
        } else {
            modPtr = builder_.getInt64(0);
        }
        builder_.CreateStore(modPtr, initCache);
        builder_.CreateStore(builder_.getInt1(true), initFlag);
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateRet(modPtr);
        }

        // ---- cached block: return cached pointer on subsequent calls ----
        builder_.SetInsertPoint(cachedBB);
        llvm::Value* cached = builder_.CreateLoad(builder_.getInt64Ty(), initCache, "cached_ptr");
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateRet(cached);
        }

        currentFunction_ = nullptr;
    }

    if (savedBB) builder_.SetInsertPoint(savedBB);

    // Emit .at.sigs section using ATSigWriter (new packed format v1)
    {
        ATSigWriter writer;

        // Map from BinSigType* to type index in the new format.
        std::map<const BinSigType*, uint32_t> binTypeToIndex;

        // Recursive: convert a BinSigType to a type index, registering it
        // if not already registered.
        std::function<uint32_t(const BinSigType&)> registerType =
            [&](const BinSigType& bt) -> uint32_t {
            const BinSigType* key = &bt;
            auto it = binTypeToIndex.find(key);
            if (it != binTypeToIndex.end()) return it->second;

            uint32_t idx;
            switch (bt.tag) {
            case BinSigType::Prim: {
                ATSigTag tag;
                switch (bt.primKind) {
                case BinSigType::PInt: tag = ATSigTag::PRIM_INT; break;
                case BinSigType::PDecimal: tag = ATSigTag::PRIM_DECIMAL; break;
                case BinSigType::PString: tag = ATSigTag::PRIM_STRING; break;
                case BinSigType::PVoid: tag = ATSigTag::PRIM_VOID; break;
                default: tag = ATSigTag::PRIM_INT; break;
                }
                idx = writer.addPrimType("", tag);
                break;
            }
            case BinSigType::Named: {
                idx = writer.addPrimType("", ATSigTag::PRIM_INT); // fallback
                break;
            }
            case BinSigType::Func: {
                uint32_t retIdx = 0;
                if (bt.returnType) retIdx = registerType(*bt.returnType);
                std::vector<uint32_t> paramIdxs;
                for (const auto& p : bt.params) {
                    paramIdxs.push_back(registerType(*p));
                }
                idx = writer.addFuncType("", retIdx, paramIdxs);
                break;
            }
            case BinSigType::Array: {
                uint32_t elemIdx = 0;
                if (bt.elementType) elemIdx = registerType(*bt.elementType);
                idx = writer.addArrayType("", elemIdx);
                break;
            }
            case BinSigType::Ptr: {
                uint32_t elemIdx = 0;
                if (bt.elementType) elemIdx = registerType(*bt.elementType);
                idx = writer.addPointerType("", elemIdx);
                break;
            }
            case BinSigType::Ref: {
                uint32_t elemIdx = 0;
                if (bt.elementType) elemIdx = registerType(*bt.elementType);
                idx = writer.addPointerType("", elemIdx); // Ref → POINTER in new format
                break;
            }
            case BinSigType::Future: {
                uint32_t elemIdx = 0;
                if (bt.elementType) elemIdx = registerType(*bt.elementType);
                idx = writer.addFutureType("", elemIdx);
                break;
            }
            case BinSigType::Tmpl: {
                idx = writer.addPrimType("", ATSigTag::PRIM_INT); // fallback
                break;
            }
            }
            binTypeToIndex[key] = idx;
            return idx;
        };

        // Register class layout types from classStructTypes_
        std::map<std::string, uint32_t> classNameToTypeIdx;
        for (const auto& kv : classStructTypes_) {
            const std::string& className = kv.first;
            const auto& fieldNamesIt = classFieldNames_.find(className);
            std::vector<std::string> fieldNames;
            if (fieldNamesIt != classFieldNames_.end()) {
                fieldNames = fieldNamesIt->second;
            }

            std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> sigFields;
            for (size_t i = 0; i < fieldNames.size(); ++i) {
                sigFields.push_back({0, ATSigFlag::PUBLIC, fieldNames[i]});
            }

            uint32_t ctorIdx = 0; // constructor type, default to 0 (prim void)
            uint32_t classIdx = writer.addClassType(className, ctorIdx, {},
                                                     sigFields);
            classNameToTypeIdx[className] = classIdx;
        }

        // Register function/meta decls from sigs_
        std::string mainSym = cfg_.moduleName + "_main";
        uint32_t mainTypeIdx = 0;
        bool mainFound = false;
        for (const auto& d : sigs_) {
            if (d.kind == BinSigDecl::Fn && d.isClosure) {
                // Closure: register CLOSURE type entry
                // Format: [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
                uint32_t retIdx = 0;
                if (d.returnType.tag != BinSigType::Prim || d.returnType.primKind != BinSigType::PUnknown) {
                    retIdx = registerType(d.returnType);
                }
                std::vector<uint32_t> paramIdxs;
                for (const auto& p : d.params) {
                    paramIdxs.push_back(registerType(*p.second));
                }
                uint32_t closureTypeIdx = writer.addClosureType(d.name, retIdx, paramIdxs);
                writer.add_decl(d.name, ATSigFlag::PUBLIC, closureTypeIdx);
            } else if (d.kind == BinSigDecl::Fn) {
                // Build function type
                uint32_t retIdx = 0;
                if (d.returnType.tag != BinSigType::Prim || d.returnType.primKind != BinSigType::PUnknown) {
                    retIdx = registerType(d.returnType);
                }
                std::vector<uint32_t> paramIdxs;
                for (const auto& p : d.params) {
                    paramIdxs.push_back(registerType(*p.second));
                }
                uint32_t funcTypeIdx = writer.addFuncType(d.name, retIdx, paramIdxs);

                // Add decl
                writer.add_decl(d.name, ATSigFlag::PUBLIC, funcTypeIdx);

                // Capture entry-point type index for v1 header metadata
                if (d.name == mainSym) {
                    mainTypeIdx = funcTypeIdx;
                    mainFound = true;
                }
            } else if (d.kind == BinSigDecl::Meta) {
                // Template declaration: create TEMPLATE_PLACEHOLDER for each
                // template param, then a FUNC type for the function signature,
                // then a TEMPLATE type record referencing the FUNC type.
                std::vector<uint32_t> placeholderIdxs;
                for (int i = 0; i < d.templateParams.size(); ++i) {
                    placeholderIdxs.push_back(writer.addPlaceholderType(
                        "", {})); // no constraints
                }
                // Build param types: map template param names to placeholder indices
                std::vector<uint32_t> paramTypeIdxs;
                for (const auto& p : d.params) {
                    uint32_t tIdx = 0;
                    // Check if param type is a template param reference (Named type)
                    if (p.second->tag == BinSigType::Named) {
                        for (size_t ti = 0; ti < d.templateParams.size(); ++ti) {
                            if (p.second->name == d.templateParams[ti]) {
                                tIdx = placeholderIdxs[ti];
                                break;
                            }
                        }
                    }
                    if (tIdx == 0) {
                        // Not a template param: register as normal type
                        tIdx = registerType(*p.second);
                    }
                    paramTypeIdxs.push_back(tIdx);
                }
                // Build return type similarly
                uint32_t retIdx = 0;
                if (d.returnType.tag == BinSigType::Named) {
                    for (size_t ti = 0; ti < d.templateParams.size(); ++ti) {
                        if (d.returnType.name == d.templateParams[ti]) {
                            retIdx = placeholderIdxs[ti];
                            break;
                        }
                    }
                }
                if (retIdx == 0 &&
                    (d.returnType.tag != BinSigType::Prim || d.returnType.primKind != BinSigType::PUnknown)) {
                    retIdx = registerType(d.returnType);
                }
                // Create FUNC type record for function signature
                uint32_t funcTypeIdx = writer.addFuncType("", retIdx, paramTypeIdxs);
                // Create TEMPLATE type record referencing the FUNC type
                std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> emptyFields;
                uint32_t tmplTypeIdx = writer.addTemplateType(
                    "", funcTypeIdx, placeholderIdxs, emptyFields);
                // Add decl pointing to the TEMPLATE type
                writer.add_decl(d.name, ATSigFlag::PUBLIC, tmplTypeIdx);
            } else if (d.kind == BinSigDecl::Alias) {
                // Alias declaration: write the target type and a decl with ALIAS flag
                uint32_t targetIdx = registerType(d.aliasTarget);
                writer.add_decl(d.name, ATSigFlag::ALIAS, targetIdx);
            } else if (d.kind == BinSigDecl::Class) {
                auto it = classNameToTypeIdx.find(d.name);
                if (it != classNameToTypeIdx.end()) {
                    writer.add_decl(d.name, ATSigFlag::PUBLIC, it->second);
                }
            }
        }

        // If <modname>_main was not in sigs_, register a default func() -> int
        // type for it so the v1 header has correct entry-point metadata.
        if (!mainFound) {
            uint32_t intIdx = writer.addPrimType("", ATSigTag::PRIM_INT);
            mainTypeIdx = writer.addFuncType(mainSym, intIdx, {});
        }

        // Emit the .at.sigs section with explicit entry-point metadata.
        // main_name = <modname>_main, main_type_index = its FUNC type index.
        std::vector<uint8_t> bytes = writer.finalize(mainSym, mainTypeIdx);
        if (!bytes.empty()) {
            auto* init = llvm::ConstantDataArray::get(context_, llvm::ArrayRef<uint8_t>(bytes));
            auto* gv = new llvm::GlobalVariable(*module_, init->getType(), true,
                llvm::GlobalValue::PrivateLinkage, init, "__at_sigs");
            gv->setSection(".at.sigs");
            gv->setAlignment(llvm::Align(1));
        }
    }

    std::string targetTriple = cfg_.targetTriple.empty()
        ? llvm::sys::getProcessTriple()
        : cfg_.targetTriple;
    module_->setTargetTriple(targetTriple);

    std::string targetErr;
    auto target = llvm::TargetRegistry::lookupTarget(targetTriple, targetErr);
    if (target) {
        llvm::TargetOptions opt;
        auto rm = llvm::Reloc::Static;
        auto targetMachine = target->createTargetMachine(targetTriple, "generic", "", opt, rm);
        if (targetMachine) {
            module_->setDataLayout(targetMachine->createDataLayout());
        }
    }

    auto result = std::make_unique<LoweredResult>();
    result->module = std::move(module_);
    result->mainSymbol = isMainModule ? "main" : initFuncName;

    for (auto& f : result->module->functions()) {
        if (!f.isDeclaration()) {
            result->exportedSymbols.push_back(f.getName().str());
        }
    }

    return result;
}

//------------------------------------------------------------------------------
// Expression lowering
//------------------------------------------------------------------------------

llvm::Value* CodeGenLower::lowerExpr(const AstPtr& node) {
    if (!node) return nullptr;
    if (node->kind == "expr" && node->children.size() == 1) {
        return lowerExpr(node->children[0]);
    }
    if (node->kind == "INTEGER") {
        try { return builder_.getInt64(std::stoll(node->text)); }
        catch (...) { return builder_.getInt64(0); }
    }
    if (node->kind == "DECIMAL") {
        try { return llvm::ConstantFP::get(builder_.getContext(), llvm::APFloat(std::stod(node->text))); }
        catch (...) { return llvm::ConstantFP::get(builder_.getContext(), llvm::APFloat(0.0)); }
    }
    if (node->kind == "STRING") {
        std::string s = node->text;
        if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
            s = s.substr(1, s.size() - 2);
        }
        std::string result;
        result.reserve(s.size());
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '\\' && i + 1 < s.size()) {
                char next = s[++i];
                switch (next) {
                    case 'n': result.push_back('\n'); break;
                    case 't': result.push_back('\t'); break;
                    case 'r': result.push_back('\r'); break;
                    case '\\': result.push_back('\\'); break;
                    case '"': result.push_back('"'); break;
                    case '\'': result.push_back('\''); break;
                    default: result.push_back('\\'); result.push_back(next); break;
                }
            } else {
                result.push_back(s[i]);
            }
        }
        s = result;
        static int strCounter = 0;
        std::string strName = "str_" + std::to_string(strCounter++);
        auto* strArray = llvm::ConstantDataArray::getString(context_, s);
        auto* strGV = new llvm::GlobalVariable(
            *module_, strArray->getType(), true,
            llvm::GlobalValue::InternalLinkage, strArray, strName);
        strGV->setAlignment(llvm::Align(1));
        llvm::Value* strPtr = builder_.CreateBitCast(strGV, builder_.getInt8PtrTy(), "str");
        return builder_.CreatePtrToInt(strPtr, builder_.getInt64Ty(), "strint");
    }

    // Import: 'path.at'  -> returns module descriptor pointer as i64
    if (node->kind == "IMPORT") {
        std::string path = node->text;
        if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
            path = path.substr(1, path.size() - 2);
        }
        size_t slash = path.find_last_of("/\\");
        std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
        size_t dot = modName.find_last_of('.');
        if (dot != std::string::npos) modName = modName.substr(0, dot);

        auto* descGV = getOrCreateModuleDescriptor(modName);
        if (!descGV) return builder_.getInt64(0);

        llvm::Value* descPtr = builder_.CreateBitCast(descGV, builder_.getInt8PtrTy(), "importdesc");
        return builder_.CreatePtrToInt(descPtr, builder_.getInt64Ty(), "importint");
    }

    if (node->kind == "IDENTIFIER") {
        auto pit = pinnedAddrs_.find(node->text);
        if (pit != pinnedAddrs_.end()) {
            llvm::Value* addr = builder_.getInt64(pit->second);
            llvm::Value* p = builder_.CreateIntToPtr(addr, builder_.getPtrTy(), "pinptr");
            return builder_.CreateLoad(builder_.getInt64Ty(), p, "pinload");
        }
        // Check if this is a captured variable (capture-by-reference closure).
        // Load closure_ptr, then address from closure field, then value from that address.
        auto cvoIt = capturedVarOffsets_.find(node->text);
        if (cvoIt != capturedVarOffsets_.end()) {
            llvm::Value* closurePtrVal = builder_.CreateLoad(builder_.getInt64Ty(), namedValues_["closure_ptr"], "closure_ptr_cap");
            llvm::Value* closurePtr = builder_.CreateIntToPtr(closurePtrVal, builder_.getPtrTy(), "closure_ptr_val");
            llvm::Value* addrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(cvoIt->second), "cap_addr_slot");
            llvm::Value* addr = builder_.CreateLoad(builder_.getInt64Ty(), addrSlot, "cap_addr_val");
            llvm::Value* addrPtr = builder_.CreateIntToPtr(addr, builder_.getPtrTy(), "cap_ptr");
            return builder_.CreateLoad(builder_.getInt64Ty(), addrPtr, node->text);
        }
        auto it = namedValues_.find(node->text);
        if (it != namedValues_.end()) {
            return builder_.CreateLoad(builder_.getInt64Ty(), it->second, node->text);
        }
        return builder_.getInt64(0);
    }

    // Address-of: & expr  -> returns i64 pointer value
    if (!node->children.empty() && node->children[0] && node->children[0]->text == "&") {
        if (node->children.size() < 2) return nullptr;
        AstPtr operand = node->children[1];

        // If operand is an IDENTIFIER with a named value, return its address directly
        if (operand && operand->kind == "IDENTIFIER") {
            auto it = namedValues_.find(operand->text);
            if (it != namedValues_.end()) {
                llvm::Value* addr = builder_.CreateBitCast(it->second, builder_.getInt8PtrTy(), "addr");
                return builder_.CreatePtrToInt(addr, builder_.getInt64Ty(), "addr_int");
            }
        }

        // Otherwise, allocate a temporary, store the value, return its address
        llvm::Value* val = lowerExpr(operand);
        if (!val) return nullptr;
        llvm::AllocaInst* alloca = builder_.CreateAlloca(builder_.getInt64Ty(), nullptr, "addr_of_tmp");
        builder_.CreateStore(val, alloca);
        llvm::Value* addr = builder_.CreateBitCast(alloca, builder_.getInt8PtrTy(), "addr");
        return builder_.CreatePtrToInt(addr, builder_.getInt64Ty(), "addr_int");
    }

    // Typeof: \`expr\`  -> returns i64 type ID
    if (!node->children.empty() && node->children[0] && node->children[0]->text == "`") {
        if (node->children.size() < 2) return nullptr;
        AstPtr operand = node->children[1];
        TypePtr t = sem_->typeOf(operand);
        if (t) {
            uint64_t typeId = std::hash<std::string>{}(t->name);
            return builder_.getInt64(typeId);
        }
        return builder_.getInt64(0);
    }

    if (node->children.size() == 3 && node->children[1]) {
        std::string op = node->children[1]->text;
        if (op == "+" || op == "-" || op == "*" || op == "/" || op == "%" ||
            op == "^" || op == "|" || op == "&" ||
            op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">=" ||
            op == "&&" || op == "||" || op == "^^") {
            llvm::Value* l = lowerExpr(node->children[0]);
            llvm::Value* r = lowerExpr(node->children[2]);
            if (!l || !r) return nullptr;
            if (op == "+") return builder_.CreateAdd(l, r, "add");
            if (op == "-") return builder_.CreateSub(l, r, "sub");
            if (op == "*") return builder_.CreateMul(l, r, "mul");
            if (op == "/") return builder_.CreateSDiv(l, r, "div");
            if (op == "%") return builder_.CreateSRem(l, r, "rem");
            if (op == "==") return builder_.CreateICmpEQ(l, r, "eq");
            if (op == "!=") return builder_.CreateICmpNE(l, r, "ne");
            if (op == "<")  return builder_.CreateICmpSLT(l, r, "lt");
            if (op == "<=") return builder_.CreateICmpSLE(l, r, "le");
            if (op == ">")  return builder_.CreateICmpSGT(l, r, "gt");
            if (op == ">=") return builder_.CreateICmpSGE(l, r, "ge");
            if (op == "&&") return builder_.CreateSelect(builder_.CreateICmpNE(l, builder_.getInt64(0), "l"),
                                builder_.CreateSelect(builder_.CreateICmpNE(r, builder_.getInt64(0), "r"),
                                    builder_.getInt64(1), builder_.getInt64(0)), builder_.getInt64(0));
            if (op == "||") return builder_.CreateSelect(builder_.CreateICmpNE(l, builder_.getInt64(0), "l"),
                                builder_.getInt64(1),
                                builder_.CreateSelect(builder_.CreateICmpNE(r, builder_.getInt64(0), "r"),
                                    builder_.getInt64(1), builder_.getInt64(0)));
            if (op == "^^") return builder_.CreateXor(l, r, "xor");
            if (op == "&") return builder_.CreateAnd(l, r, "band");
            if (op == "|") return builder_.CreateOr(l, r, "bor");
            if (op == "^") return builder_.CreateXor(l, r, "bxor");
        }
    }

    {
        bool hasDot = false;
        for (const auto& c : node->children) if (c && (c->text == "." || c->text == ".$")) { hasDot = true; break; }
        if (hasDot) {
            bool hasCall = false;
            for (const auto& c : node->children) if (c && c->text == "(") { hasCall = true; break; }
            if (!hasCall) {
                AstPtr baseNode = nullptr;
                std::string memberName;
                for (const auto& c : node->children) {
                    if (c && c->kind == "expr" && !baseNode) baseNode = c;
                    if (c && c->kind == "IDENTIFIER") memberName = c->text;
                }
                llvm::Value* base = baseNode ? lowerExpr(baseNode) : nullptr;
                if (!base || memberName.empty()) return nullptr;

                if (baseNode && importedModules_.count(baseNode->children[0]->text)) {
                    std::string modName = importedModules_[baseNode->children[0]->text];
                    auto* descGV = getOrCreateModuleDescriptor(modName);
                    if (descGV) {
                        // Find field index for this member in the module's exports
                        auto eit = importedModuleExports_.find(modName);
                        if (eit != importedModuleExports_.end()) {
                            const auto& fns = eit->second;
                            size_t fieldIdx = 0;
                            bool found = false;
                            for (size_t i = 0; i < fns.size(); ++i) {
                                if (fns[i] == memberName) {
                                    fieldIdx = i;
                                    found = true;
                                    break;
                                }
                            }
                            if (found) {
                                // GEP into descriptor, load function pointer, return as i64
                                llvm::Value* descPtr = builder_.CreateBitCast(descGV, builder_.getInt8PtrTy(), "moddesc");
                                llvm::Value* fieldPtr = builder_.CreateGEP(builder_.getInt8PtrTy(), descPtr, builder_.getInt64((int64_t)fieldIdx), "modfield");
                                llvm::Value* fnPtr = builder_.CreateLoad(builder_.getInt8PtrTy(), fieldPtr, "modfn");
                                llvm::Value* fnInt = builder_.CreatePtrToInt(fnPtr, builder_.getInt64Ty(), "modfnint");
                                return fnInt;
                            }
                        }
                    }
                }
                return builder_.getInt64(0);
            }
        }
    }

    if (!node->children.empty() && node->children[0] && node->children[0]->text == "@") {
        llvm::Function* fn = emitTemplateMetaFunc(node->text, node);
        if (fn) {
            return builder_.CreatePtrToInt(fn, builder_.getInt64Ty(), "fnptr");
        }
    }

    {
        bool hasCall = false;
        for (const auto& c : node->children) if (c && c->text == "(") { hasCall = true; break; }
        if (hasCall) {
            // Handle IDENTIFIER .$ IDENTIFIER(...) — module method call
            // io.$println("hello") → calls io_println(io, "hello")
            if (node->children.size() >= 4 &&
                node->children[1] && node->children[1]->text == ".$" &&
                node->children[2] && node->children[2]->kind == "IDENTIFIER") {
                std::string moduleName;
                if (node->children[0] && node->children[0]->kind == "expr" &&
                    !node->children[0]->children.empty() &&
                    node->children[0]->children[0] &&
                    node->children[0]->children[0]->kind == "IDENTIFIER") {
                    moduleName = node->children[0]->children[0]->text;
                } else if (node->children[0] && node->children[0]->kind == "IDENTIFIER") {
                    moduleName = node->children[0]->text;
                } else {
                    moduleName = "";
                }
                std::string funcName = node->children[2]->text;

                auto it = importedModules_.find(moduleName);
                if (it != importedModules_.end() && !funcName.empty()) {
                    std::string extName = moduleName + "_" + funcName;
                    std::vector<llvm::Type*> callArgTys;
                    // Self argument (module object address)
                    callArgTys.push_back(builder_.getInt64Ty());
                    // User arguments from expr_list
                    for (const auto& c : node->children) {
                        if (c && c->kind == "expr_list") {
                            for (const auto& a : c->children) {
                                if (a && a->kind == "expr") {
                                    callArgTys.push_back(builder_.getInt64Ty());
                                }
                            }
                        }
                    }
                    llvm::FunctionType* callFnTy = llvm::FunctionType::get(builder_.getInt64Ty(), callArgTys, false);
                    llvm::Function* extFn = module_->getFunction(extName);
                    if (!extFn) {
                        extFn = llvm::Function::Create(callFnTy, llvm::Function::ExternalLinkage, extName, module_.get());
                    }

                    // Collect call args: self (module var) + user args
                    std::vector<llvm::Value*> callArgs;
                    auto selfIt = namedValues_.find(moduleName);
                    if (selfIt != namedValues_.end()) {
                        callArgs.push_back(builder_.CreateLoad(builder_.getInt64Ty(), selfIt->second, moduleName));
                    } else {
                        callArgs.push_back(builder_.getInt64(0));
                    }
                    for (const auto& c : node->children) {
                        if (c && c->kind == "expr") {
                            if (c == node->children[0]) continue;       // skip base IDENTIFIER
                            if (c->kind == "IDENTIFIER" && c->text == funcName) continue; // skip method name
                            if (c->text == "." || c->text == ".$") continue; // skip dot
                            if (c->text == "(" || c->text == ")") continue; // skip parens
                            llvm::Value* v = lowerExpr(c);
                            if (v) callArgs.push_back(v);
                        }
                        if (c && c->kind == "expr_list") {
                            for (const auto& a : c->children) {
                                if (a && a->kind == "expr") {
                                    llvm::Value* v = lowerExpr(a);
                                    if (v) callArgs.push_back(v);
                                }
                            }
                        }
                    }
                    return builder_.CreateCall(extFn, llvm::makeArrayRef(callArgs), "modcall");
                }
            }

            std::string calleeName;
            if (node->children.size() >= 2 &&
                node->children[0] && node->children[0]->kind == "expr") {
                AstPtr baseExpr = node->children[0];
                bool hasDot = false;
                for (const auto& c : baseExpr->children) {
                    if (c && (c->text == "." || c->text == ".$")) { hasDot = true; break; }
                }
                if (hasDot) {
                    std::string moduleName;
                    std::string funcName;

                    // Walk the member access chain to extract module name and member path.
                    // For io.stdout.write: moduleName="io", funcName="stdout_write"
                    // For io.println: moduleName="io", funcName="println"
                    AstPtr walkNode = baseExpr;
                    // Find the leftmost IDENTIFIER (module name)
                    while (walkNode) {
                        if (walkNode->kind == "IDENTIFIER") {
                            moduleName = walkNode->text;
                            break;
                        }
                        if (walkNode->kind == "expr" && !walkNode->children.empty()) {
                            walkNode = walkNode->children[0];
                        } else {
                            break;
                        }
                    }

                    // Collect all IDENTIFIERs after dots (the member path)
                    std::vector<std::string> memberPath;
                    std::function<void(const AstPtr&)> collectMembers = [&](const AstPtr& node) {
                        if (!node) return;
                        if (node->kind == "IDENTIFIER" && node->text != moduleName) {
                            memberPath.push_back(node->text);
                        }
                        for (const auto& c : node->children) {
                            if (c && c->text == ".") continue;
                            collectMembers(c);
                        }
                    };
                    collectMembers(baseExpr);

                    for (size_t i = 0; i < memberPath.size(); ++i) {
                        if (i > 0) funcName += "_";
                        funcName += memberPath[i];
                    }
                    auto it = importedModules_.find(moduleName);
                    if (it != importedModules_.end() && !funcName.empty()) {
                        // Call imported module function via external declaration
                        // (JIT resolves the symbol at runtime from imported module IR)
                        std::string extName = moduleName + "_" + funcName;
                        std::vector<llvm::Type*> callArgTys;
                        for (const auto& c : node->children) {
                            if (c && c->kind == "expr") {
                                if (c == node->children[0]) continue;
                                callArgTys.push_back(builder_.getInt64Ty());
                            }
                            if (c && c->kind == "expr_list") {
                                for (const auto& a : c->children) {
                                    if (a && a->kind == "expr") {
                                        callArgTys.push_back(builder_.getInt64Ty());
                                    }
                                }
                            }
                        }
                        llvm::FunctionType* callFnTy = llvm::FunctionType::get(builder_.getInt64Ty(), callArgTys, false);
                        llvm::Function* extFn = module_->getFunction(extName);
                        if (!extFn) {
                            extFn = llvm::Function::Create(callFnTy, llvm::Function::ExternalLinkage, extName, module_.get());
                        }

                        // Collect call args
                        std::vector<llvm::Value*> callArgs;
                        for (const auto& c : node->children) {
                            if (c && c->kind == "expr") {
                                if (c == node->children[0]) continue;
                                llvm::Value* v = lowerExpr(c);
                                if (v) callArgs.push_back(v);
                            }
                            if (c && c->kind == "expr_list") {
                                for (const auto& a : c->children) {
                                    if (a && a->kind == "expr") {
                                        llvm::Value* v = lowerExpr(a);
                                        if (v) callArgs.push_back(v);
                                    }
                                }
                            }
                        }
                        return builder_.CreateCall(extFn, llvm::makeArrayRef(callArgs), "modcall");
                    }
                }
            }
            if (calleeName.empty()) {
                if (node->children[0] && node->children[0]->kind == "expr" && !node->children[0]->children.empty()) {
                    if (node->children[0]->children[0] && node->children[0]->children[0]->kind == "IDENTIFIER") {
                        calleeName = node->children[0]->children[0]->text;
                    }
                }
                if (calleeName.empty()) {
                    for (const auto& c : node->children) {
                        if (c && c->kind == "IDENTIFIER") { calleeName = c->text; break; }
                    }
                }
            }
            std::vector<llvm::Value*> args;
            for (const auto& c : node->children) {
                if (c && c->kind == "expr") {
                    if (c == node->children[0]) continue;
                    if (c->children.size() == 1 && c->children[0] && c->children[0]->kind == "IDENTIFIER" && c->children[0]->text == calleeName) continue;
                    llvm::Value* v = lowerExpr(c);
                    if (v) args.push_back(v);
                }
                if (c && c->kind == "expr_list") {
                    for (const auto& a : c->children) {
                        if (a && a->kind == "expr") {
                            llvm::Value* v = lowerExpr(a);
                            if (v) args.push_back(v);
                        }
                    }
                }
            }

            // --- Closure call: callee is a closure variable ---
            // Call convention: fn_ptr(closure_ptr, user_args...) -> i64
            // closure_ptr is the value stored in the variable's alloca.
            // fn_ptr is loaded at offset 0 of the closure struct.
            auto ccIt = closureCaptureCount_.find(calleeName);
            if (ccIt != closureCaptureCount_.end() && ccIt->second > 0) {
                auto nvIt = namedValues_.find(calleeName);
                if (nvIt != namedValues_.end()) {
                    llvm::Value* closurePtrVal = builder_.CreateLoad(builder_.getInt64Ty(), nvIt->second, calleeName + "_closure");
                    llvm::Value* closurePtr = builder_.CreateIntToPtr(closurePtrVal, builder_.getPtrTy(), "closure_ptr_val");
                    llvm::Value* fnPtrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(0), "closure_fn_slot");
                    llvm::Value* fnPtr = builder_.CreateLoad(builder_.getInt64Ty(), fnPtrSlot, "closure_fn_ptr");

                    // Build call type: (closure_ptr i64, user_args...) -> i64
                    std::vector<llvm::Type*> callArgTys;
                    callArgTys.push_back(builder_.getInt64Ty()); // closure_ptr
                    for (auto& a : args) callArgTys.push_back(a->getType());

                    llvm::FunctionType* callFnTy = llvm::FunctionType::get(builder_.getInt64Ty(), callArgTys, false);

                    // Collect call args: closure_ptr first, then user args
                    std::vector<llvm::Value*> callArgs;
                    callArgs.push_back(closurePtrVal);
                    for (auto& a : args) callArgs.push_back(a);

                    return builder_.CreateCall(callFnTy, fnPtr, callArgs, "closure_call");
                }
            }

            if (auto* fn = module_->getFunction(mangleName(calleeName))) {
                return builder_.CreateCall(fn, args, "call");
            }
            // Check namedValues_ for template meta functions (e.g., f_meta stored as "f")
            if (auto it = namedValues_.find(calleeName); it != namedValues_.end()) {
                if (auto* fn = llvm::dyn_cast<llvm::Function>(it->second)) {
                    return builder_.CreateCall(fn, args, "call");
                }
            }
            // Declare external function and call directly (JIT resolves symbol at runtime)
            {
                std::vector<llvm::Type*> argTys(args.size(), builder_.getInt64Ty());
                llvm::FunctionType* fnTy = llvm::FunctionType::get(builder_.getInt64Ty(), argTys, false);
                llvm::Function* extFn = llvm::Function::Create(fnTy, llvm::Function::ExternalLinkage, calleeName, module_.get());
                return builder_.CreateCall(extFn, args, "extcall");
            }
        }
    }

    if (!node->children.empty() && node->children[0] && node->children[0]->text == "[") {
        std::vector<llvm::Value*> elems;
        for (const auto& c : node->children) {
            if (c && c->kind == "expr") {
                llvm::Value* v = lowerExpr(c);
                if (!v) return nullptr;
                elems.push_back(v);
            }
        }
        if (elems.empty()) {
            return builder_.getInt64(0);
        }
        llvm::Value* n = builder_.getInt64(elems.size());
        llvm::Value* size = builder_.CreateMul(n, builder_.getInt64(8), "arrsize");
        llvm::Function* mallocFn = module_->getFunction("at_malloc");
        if (!mallocFn) {
            llvm::FunctionType* mallocType = llvm::FunctionType::get(builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
            mallocFn = llvm::Function::Create(mallocType, llvm::Function::ExternalLinkage, "at_malloc", module_.get());
        }
        llvm::Value* rawPtr = builder_.CreateCall(mallocFn, {size}, "arrptr");
        llvm::Value* arrPtr = builder_.CreateBitCast(rawPtr, builder_.getPtrTy(), "arr");
        for (size_t i = 0; i < elems.size(); ++i) {
            llvm::Value* idx = builder_.getInt64(i);
            llvm::Value* slot = builder_.CreateGEP(builder_.getInt64Ty(), arrPtr, idx, "slot");
            builder_.CreateStore(elems[i], slot);
        }
        return builder_.CreatePtrToInt(arrPtr, builder_.getInt64Ty(), "arrint");
    }

    if (!node->children.empty() && node->children[0] && node->children[0]->text == "[") {
        AstPtr baseNode = nullptr;
        AstPtr idxNode = nullptr;
        for (const auto& c : node->children) {
            if (c && c->kind == "expr") {
                if (!baseNode) baseNode = c;
                else if (!idxNode) idxNode = c;
            }
        }
        llvm::Value* base = baseNode ? lowerExpr(baseNode) : nullptr;
        if (!base) return nullptr;
        llvm::Value* idx = idxNode ? lowerExpr(idxNode) : builder_.getInt64(0);
        if (!idx) return nullptr;
        llvm::Value* ptr = builder_.CreateIntToPtr(base, builder_.getPtrTy(), "arrptr");
        llvm::Value* slot = builder_.CreateGEP(builder_.getInt64Ty(), ptr, idx, "idxslot");
        return builder_.CreateLoad(builder_.getInt64Ty(), slot, "idxval");
    }

    if (!node->children.empty() && node->children[0] && node->children[0]->text == "<{") {
        std::string className;
        for (const auto& c : node->children) {
            if (c && c->kind == "IDENTIFIER") { className = c->text; break; }
        }
        std::vector<llvm::Value*> args;
        AstPtr argsNode = nullptr;
        for (const auto& c : node->children) {
            if (c && c->kind == "expr_list") { argsNode = c; break; }
        }
        if (argsNode) {
            for (const auto& a : argsNode->children) {
                if (a && a->kind == "expr") {
                    llvm::Value* arg = lowerExpr(a);
                    if (arg) args.push_back(arg);
                }
            }
            if (functions_.count(className)) {
                return builder_.CreateCall(functions_[className], args, "newobj");
            }
            if (auto* fn = module_->getFunction(className)) {
                return builder_.CreateCall(fn, args, "newobj");
            }
            return builder_.getInt64(0);
        }
    }

    for (const auto& c : node->children) {
        if (c && c->kind == "expr") {
            llvm::Value* v = lowerExpr(c);
            if (v) return v;
        }
    }
    return nullptr;
}

//------------------------------------------------------------------------------
// Statement lowering
//------------------------------------------------------------------------------

void CodeGenLower::lowerStmt(const AstPtr& node) {
    if (!node) return;

    if (node->kind == "scope" || node->kind == "start") {
        for (const auto& c : node->children) lowerStmt(c);
        return;
    }
    if (node->kind != "stmt") return;

    if (node->children.empty()) return;
    const AstPtr& first = node->children[0];
    if (first && first->kind == "CHAR(123)") {
        auto savedNamed = namedValues_;
        for (const auto& c : node->children) lowerStmt(c);
        namedValues_ = std::move(savedNamed);
        return;
    }

    if (first && first->kind == "IDENTIFIER" && node->children.size() >= 2 &&
        node->children[1] && node->children[1]->kind == "declare") {
        std::string varName = first->text;
        llvm::Type* varType = builder_.getInt64Ty();
        llvm::Function* fn = builder_.GetInsertBlock()->getParent();
        llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, varName, varType);

        for (size_t i = 0; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "CHAR(61)" &&
                i + 1 < node->children.size()) {
                AstPtr initNode = node->children[i + 1];
                if (initNode && initNode->kind == "expr" && !initNode->children.empty() &&
                    initNode->children[0] && initNode->children[0]->text == "@") {
                    // Function literal assignment: @ (...) {...}
                    std::string fname = varName;

                    // Collect param names from func_arg_declare_list
                    std::set<std::string> paramNames;
                    for (const auto& p : initNode->children) {
                        if (p && p->kind == "func_arg_declare_list") {
                            for (const auto& pp : p->children) {
                                if (pp && pp->kind == "func_arg_declare" && !pp->children.empty() &&
                                    pp->children[0] && pp->children[0]->kind == "IDENTIFIER") {
                                    paramNames.insert(pp->children[0]->text);
                                }
                            }
                        }
                    }

                    // --- Closure detection: find free variables referenced in body ---
                    // Collect identifiers from body scope, skipping nested scopes,
                    // parameter declarations, and nested function literals.
                    std::vector<std::string> freeVarNames;
                    std::vector<llvm::Value*> freeVarValues;
                    for (const auto& c : initNode->children) {
                        if (c && c->kind == "scope") {
                            std::vector<std::string> candidates;
                            collectFreeVarCandidatesCodegen(c, candidates);
                            std::sort(candidates.begin(), candidates.end());
                            candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

                            for (const auto& name : candidates) {
                                if (paramNames.count(name)) continue;
                                auto it = namedValues_.find(name);
                                if (it != namedValues_.end()) {
                                    // Box captured variable in a heap cell so it survives
                                    // the enclosing function (fixes use-after-return for
                                    // escaping closures). Both outer scope and closure share
                                    // the same cell → capture-by-reference semantics.
                                    llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                                    llvm::Value* cellSize = builder_.getInt64(8);
                                    llvm::Function* mallocFn = module_->getFunction("at_malloc");
                                    if (!mallocFn) {
                                        llvm::FunctionType* mallocType =
                                            llvm::FunctionType::get(builder_.getPtrTy(),
                                                                    {builder_.getInt64Ty()}, false);
                                        mallocFn = llvm::Function::Create(mallocType,
                                            llvm::Function::ExternalLinkage, "at_malloc", module_.get());
                                    }
                                    llvm::Value* cellPtr =
                                        builder_.CreateCall(mallocFn, {cellSize}, name + "_cell");
                                    // Store initial value into the cell.
                                    llvm::Value* val =
                                        builder_.CreateLoad(builder_.getInt64Ty(), it->second, name + "_val");
                                    builder_.CreateStore(val, cellPtr);
                                    // Update outer scope to reference the cell (capture-by-ref).
                                    namedValues_[name] = cellPtr;
                                    // Store cell address (not stack alloca) in closure.
                                    freeVarNames.push_back(name);
                                    freeVarValues.push_back(
                                        builder_.CreatePtrToInt(cellPtr, builder_.getInt64Ty(),
                                                                name + "_cell_addr"));
                                }
                            }
                        }
                    }

                    uint32_t numCaptured = static_cast<uint32_t>(freeVarValues.size());

                    if (numCaptured > 0) {
                        // Emit closure struct: { fn_ptr, captured_0, ..., captured_{N-1} }
                        // Save original namedValues_ for captured vars so outer scope
                        // can still reference them after emitClosure returns.
                        std::map<std::string, llvm::Value*> savedCapturedVals;
                        for (const auto& name : freeVarNames) {
                            auto nit = namedValues_.find(name);
                            if (nit != namedValues_.end())
                                savedCapturedVals[name] = nit->second;
                        }
                        llvm::Value* closurePtr = emitClosure(fname, initNode, freeVarNames, freeVarValues);
                        closureCaptureCount_[fname] = numCaptured;
                        closureUserParamCount_[fname] = static_cast<uint32_t>(paramNames.size());
                        // Restore original namedValues_ for captured vars
                        for (const auto& kv : savedCapturedVals)
                            namedValues_[kv.first] = kv.second;
                        builder_.CreateStore(closurePtr, alloca);
                    } else {
                        llvm::Function* tmplFn = emitTemplateMetaFunc(fname, initNode);
                        if (tmplFn) {
                            templateFunctions_[fname] = tmplFn;
                            namedValues_[fname] = tmplFn;
                            builder_.CreateStore(tmplFn, alloca);
                        }
                    }
                } else {
                    llvm::Value* initVal = lowerExpr(node->children[i + 1]);
                    if (initVal) builder_.CreateStore(initVal, alloca);
                }
            }
        }
        // IDENTIFIER : import 'file.o' — bind variable to module entry point
        for (size_t i = 0; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "expr" &&
                !node->children[i]->children.empty() &&
                node->children[i]->children[0] &&
                node->children[i]->children[0]->kind == "IMPORT") {
                std::string path = node->children[i]->children[0]->text;
                if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
                    path = path.substr(1, path.size() - 2);
                }
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);

                // Declare <modname>_main as an external function
                std::string mainSym = modName + "_main";
                llvm::FunctionType* mainTy = llvm::FunctionType::get(
                    builder_.getInt64Ty(), false);
                llvm::Function* mainFn = module_->getFunction(mainSym);
                if (!mainFn) {
                    mainFn = llvm::Function::Create(mainTy, llvm::Function::ExternalLinkage,
                                                    mainSym, module_.get());
                }

                // Call <modname>_main() to get the module object pointer,
                // store into the variable's alloca.
                llvm::Value* callResult = builder_.CreateCall(mainFn, {}, "main_call");
                builder_.CreateStore(callResult, alloca);

                // Register module for dot-member access
                importedModules_[varName] = modName;

                // Check if imported symbol is a closure type for closure-call detection
                if (sem_) {
                    SymbolPtr importedSym = sem_->globalScope()->lookup(varName);
                    if (importedSym && importedSym->type) {
                        if (std::dynamic_pointer_cast<ClosureType>(importedSym->type)) {
                            closureCaptureCount_[varName] = 1; // marker for closure call
                        }
                    }
                }

                break;
            }
        }
        namedValues_[varName] = alloca;
        return;
    }

    if (first && first->kind == "IDENTIFIER" && node->children.size() >= 3 &&
        node->children[1] && node->children[1]->kind == "ALIAS_PUBLIC") {
        AstPtr tmplNode = nullptr;
        for (size_t i = 2; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "anonymous_template") {
                tmplNode = node->children[i];
                break;
            }
        }
        if (tmplNode) {
            std::string funcName = first->text;
            if (templateFunctions_.count(funcName)) return;
            llvm::Function* tmplFn = emitTemplateMetaFunc(funcName, tmplNode);
            if (tmplFn) {
                templateFunctions_[funcName] = tmplFn;
                namedValues_[funcName] = tmplFn;
            }
            return;
        }
    }

    if (node->children.size() == 3 && node->children[0] && node->children[0]->kind == "IDENTIFIER" &&
        node->children[1] && node->children[1]->kind == "ALIAS_PUBLIC" &&
        node->children[2] && node->children[2]->kind == "expr") {
        AstPtr rhsExpr = node->children[2];
        if (rhsExpr && rhsExpr->kind == "expr" && !rhsExpr->children.empty() &&
            rhsExpr->children[0] && rhsExpr->children[0]->text == "@") {
            std::string funcName = node->children[0]->text;
            llvm::Function* fn = emitTemplateMetaFunc(funcName, rhsExpr);
            if (fn) {
                templateFunctions_[funcName] = fn;
                namedValues_[funcName] = fn;
            }
        }
        return;
    }

    if (node->children.size() == 1 &&
        node->children[0] && node->children[0]->kind == "expr" &&
        node->children[0]->children.size() >= 5 &&
        node->children[0]->children[0] && node->children[0]->children[0]->kind == "IDENTIFIER" &&
        node->children[0]->children[1] && node->children[0]->children[1]->text == "." &&
        node->children[0]->children[2] && node->children[0]->children[2]->kind == "IDENTIFIER" &&
        node->children[0]->children[3] && node->children[0]->children[3]->kind == "CHAR(61)" &&
        node->children[0]->children[4] && node->children[0]->children[4]->kind == "expr") {
        std::string funcName = node->children[0]->children[2]->text;
        AstPtr rhsExpr = node->children[0]->children[4];
        if (rhsExpr && rhsExpr->kind == "expr" && !rhsExpr->children.empty() &&
            rhsExpr->children[0] && rhsExpr->children[0]->text == "@") {
            llvm::Function* fn = emitTemplateMetaFunc(funcName, rhsExpr);
            if (fn) {
                templateFunctions_[funcName] = fn;
                namedValues_[funcName] = fn;
            }
        }
        return;
    }

    if (node->children.size() == 3 && node->children[1] && node->children[1]->kind == "CHAR(61)") {
        std::string varName;
        if (node->children[0] && node->children[0]->kind == "expr" &&
            node->children[0]->children.size() >= 1 &&
            node->children[0]->children[0] && node->children[0]->children[0]->kind == "IDENTIFIER") {
            varName = node->children[0]->children[0]->text;
        } else if (node->children[0] && node->children[0]->kind == "IDENTIFIER") {
            varName = node->children[0]->text;
        }
        if (varName.empty()) return;

        // Check if assigning to a captured variable (capture-by-reference closure).
        // Load closure_ptr, then address from closure field, then store val to that address.
        auto cvoIt = capturedVarOffsets_.find(varName);
        if (cvoIt != capturedVarOffsets_.end()) {
            llvm::Value* val = lowerExpr(node->children[2]);
            if (val) {
                llvm::Value* closurePtrVal = builder_.CreateLoad(builder_.getInt64Ty(), namedValues_["closure_ptr"], "closure_ptr_cap_assign");
                llvm::Value* closurePtr = builder_.CreateIntToPtr(closurePtrVal, builder_.getPtrTy(), "closure_ptr_val_assign");
                llvm::Value* addrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(cvoIt->second), "cap_addr_slot_assign");
                llvm::Value* addr = builder_.CreateLoad(builder_.getInt64Ty(), addrSlot, "cap_addr_val_assign");
                llvm::Value* addrPtr = builder_.CreateIntToPtr(addr, builder_.getPtrTy(), "cap_ptr_assign");
                builder_.CreateStore(val, addrPtr);
            }
            return;
        }

        auto it = namedValues_.find(varName);
        if (it != namedValues_.end()) {
            llvm::Value* val = lowerExpr(node->children[2]);
            if (val) builder_.CreateStore(val, it->second);
        } else {
            AstPtr rhs = node->children[2];
            if (rhs && rhs->kind == "expr" && rhs->children.size() == 1 &&
                rhs->children[0] && rhs->children[0]->kind == "IMPORT") {
                std::string path = rhs->children[0]->text;
                if (path.size() >= 2 && (path.front() == '"' || path.front() == '\'')) {
                    path = path.substr(1, path.size() - 2);
                }
                size_t slash = path.find_last_of("/\\");
                std::string modName = (slash != std::string::npos) ? path.substr(slash + 1) : path;
                size_t dot = modName.find_last_of('.');
                if (dot != std::string::npos) modName = modName.substr(0, dot);
                importedModules_[varName] = modName;

                // Create/get module descriptor global for this imported module
                auto* descGV = getOrCreateModuleDescriptor(modName);
                if (!descGV) {
                    std::cerr << "codegen: no exports for imported module '" << modName << "'\n";
                    return;
                }

                // Import expression returns ptrtoint(descriptor, i64)
                llvm::Value* descPtr = builder_.CreateBitCast(descGV, builder_.getInt8PtrTy(), "importdesc");
                llvm::Value* descInt = builder_.CreatePtrToInt(descPtr, builder_.getInt64Ty(), "importint");

                llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, varName, builder_.getInt64Ty());
                builder_.CreateStore(descInt, alloca);
                namedValues_[varName] = alloca;
            } else {
                AstPtr rhsExpr = node->children[2];
                if (rhsExpr && rhsExpr->kind == "expr" && !rhsExpr->children.empty() &&
                    rhsExpr->children[0] && rhsExpr->children[0]->text == "@") {
                    // Function literal assignment: @ (...) {...}
                    std::string fname = varName;

                    // --- Closure detection: find free variables referenced in body ---
                    std::vector<std::string> freeVarNames;
                    std::vector<llvm::Value*> freeVarValues;
                    for (const auto& c : rhsExpr->children) {
                        if (c && c->kind == "scope") {
                            std::vector<std::string> candidates;
                            collectFreeVarCandidatesCodegen(c, candidates);
                            std::sort(candidates.begin(), candidates.end());
                            candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

                            // Get param names to exclude them from free vars.
                            std::set<std::string> paramNames;
                            for (const auto& p : rhsExpr->children) {
                                if (p && p->kind == "func_arg_declare_list") {
                                    for (const auto& pp : p->children) {
                                        if (pp && pp->kind == "func_arg_declare" && !pp->children.empty() &&
                                            pp->children[0] && pp->children[0]->kind == "IDENTIFIER") {
                                            paramNames.insert(pp->children[0]->text);
                                        }
                                    }
                                }
                            }

                            for (const auto& name : candidates) {
                                if (paramNames.count(name)) continue;
                                auto it = namedValues_.find(name);
                                if (it != namedValues_.end()) {
                                    // Box captured variable in a heap cell so it survives
                                    // the enclosing function (fixes use-after-return for
                                    // escaping closures). Both outer scope and closure share
                                    // the same cell → capture-by-reference semantics.
                                    llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                                    llvm::Value* cellSize = builder_.getInt64(8);
                                    llvm::Function* mallocFn = module_->getFunction("at_malloc");
                                    if (!mallocFn) {
                                        llvm::FunctionType* mallocType =
                                            llvm::FunctionType::get(builder_.getPtrTy(),
                                                                    {builder_.getInt64Ty()}, false);
                                        mallocFn = llvm::Function::Create(mallocType,
                                            llvm::Function::ExternalLinkage, "at_malloc", module_.get());
                                    }
                                    llvm::Value* cellPtr =
                                        builder_.CreateCall(mallocFn, {cellSize}, name + "_cell");
                                    // Store initial value into the cell.
                                    llvm::Value* val =
                                        builder_.CreateLoad(builder_.getInt64Ty(), it->second, name + "_val");
                                    builder_.CreateStore(val, cellPtr);
                                    // Update outer scope to reference the cell (capture-by-ref).
                                    namedValues_[name] = cellPtr;
                                    // Store cell address (not stack alloca) in closure.
                                    freeVarNames.push_back(name);
                                    freeVarValues.push_back(
                                        builder_.CreatePtrToInt(cellPtr, builder_.getInt64Ty(),
                                                                name + "_cell_addr"));
                                }
                            }
                        }
                    }

                    uint32_t numCaptured = static_cast<uint32_t>(freeVarValues.size());

                    if (numCaptured > 0) {
                        // Emit closure struct: { fn_ptr, captured_0, ..., captured_{N-1} }
                        // Save original namedValues_ for captured vars so outer scope
                        // can still reference them after emitClosure returns.
                        std::map<std::string, llvm::Value*> savedCapturedVals;
                        for (const auto& name : freeVarNames) {
                            auto nit = namedValues_.find(name);
                            if (nit != namedValues_.end())
                                savedCapturedVals[name] = nit->second;
                        }
                        llvm::Value* closurePtr = emitClosure(fname, rhsExpr, freeVarNames, freeVarValues);
                        closureCaptureCount_[fname] = numCaptured;
                        // Restore original namedValues_ for captured vars
                        for (const auto& kv : savedCapturedVals)
                            namedValues_[kv.first] = kv.second;
                        // Store closure pointer (i64) in an alloca for the variable
                        llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                        llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, varName, builder_.getInt64Ty());
                        builder_.CreateStore(closurePtr, alloca);
                        namedValues_[varName] = alloca;
                    } else {
                        llvm::Function* tmplFn = emitTemplateMetaFunc(fname, rhsExpr);
                        if (tmplFn) {
                            templateFunctions_[fname] = tmplFn;
                            namedValues_[varName] = tmplFn;
                        }
                    }
                } else {
                    llvm::GlobalVariable* gv = new llvm::GlobalVariable(
                        *module_, builder_.getInt64Ty(), false,
                        llvm::GlobalValue::ExternalLinkage,
                        llvm::ConstantInt::get(module_->getContext(), llvm::APInt(64, 0)), varName);
                    llvm::Value* rhsVal = lowerExpr(node->children[2]);
                    if (rhsVal) builder_.CreateStore(rhsVal, gv);
                    namedValues_[varName] = gv;
                }
            }
        }
        return;
    }

    if (first && first->kind == "RETURN") {
        llvm::Value* retVal = builder_.getInt64(0);
        if (node->children.size() >= 2) {
            llvm::Value* v = lowerExpr(node->children[1]);
            if (v) retVal = v;
        }
        builder_.CreateRet(retVal);
        return;
    }

    // If statement: expr ? { scope } [: { scope }]
    // children[0] = condition expr, children[1] = CHAR(63) (?)
    // children[2] = {, children[3] = then-scope, children[4] = }
    // optional: children[5] = :, children[6] = {, children[7] = else-scope, children[8] = }
    if (node->children.size() >= 2 && node->children[1] && node->children[1]->kind == "CHAR(63)") {
        llvm::Function* fn = builder_.GetInsertBlock()->getParent();

        // Evaluate condition expression
        llvm::Value* condVal = lowerExpr(node->children[0]);
        if (!condVal) return;

        // Condition is true if non-zero (i64) or directly i1 (from comparison)
        llvm::Value* cond;
        if (condVal->getType()->isIntegerTy(1)) {
            cond = condVal;
        } else {
            cond = builder_.CreateICmpNE(condVal, builder_.getInt64(0), "if_cond");
        }

        // Find then-scope and else-scope
        AstPtr thenScope = nullptr;
        AstPtr elseScope = nullptr;
        bool hasElse = false;
        for (size_t i = 2; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "scope") {
                if (!thenScope) thenScope = node->children[i];
                else { elseScope = node->children[i]; hasElse = true; }
            }
        }
        if (!thenScope) return;

        llvm::BasicBlock* thenBB = llvm::BasicBlock::Create(context_, "if.then", fn);
        llvm::BasicBlock* endBB = llvm::BasicBlock::Create(context_, "if.end", fn);
        llvm::BasicBlock* elseBB = hasElse ? llvm::BasicBlock::Create(context_, "if.else", fn) : nullptr;

        builder_.CreateCondBr(cond, thenBB, elseBB ? elseBB : endBB);

        // Then block
        builder_.SetInsertPoint(thenBB);
        lowerStmt(thenScope);
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateBr(endBB);
        }

        // Else block
        if (elseBB && elseScope) {
            builder_.SetInsertPoint(elseBB);
            lowerStmt(elseScope);
            if (!builder_.GetInsertBlock()->getTerminator()) {
                builder_.CreateBr(endBB);
            }
        }

        builder_.SetInsertPoint(endBB);
        return;
    }

    if (first && first->kind == "CHAR(42)" && node->children.size() >= 2 && node->children[1] && node->children[1]->kind == "CHAR(40)") {
        // Unwrap: * (expr_list) { scope } [: { scope }]
        // Evaluate each expression → pointer, load value, bind to identifier name, execute scope
        AstPtr exprList = findChild(node, "expr_list");
        auto savedNamed = namedValues_;
        if (exprList) {
            for (const auto& e : exprList->children) {
                if (!e || e->kind != "expr") continue;
                llvm::Value* ptrVal = lowerExpr(e);
                if (!ptrVal) continue;

                // Get the identifier name from the expression
                std::string varName;
                if (e->children.size() == 1 && e->children[0] && e->children[0]->kind == "IDENTIFIER") {
                    varName = e->children[0]->text;
                }

                if (!varName.empty()) {
                    // inttoptr to i8*, load i64 from that address
                    llvm::Value* ptr = builder_.CreateIntToPtr(ptrVal, builder_.getPtrTy(), "unwrap_ptr");
                    llvm::Value* loaded = builder_.CreateLoad(builder_.getInt64Ty(), ptr, "unwrap_val");

                    llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                    llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, varName, builder_.getInt64Ty());
                    builder_.CreateStore(loaded, alloca);
                    namedValues_[varName] = alloca;
                }
            }
        }

        // Execute scope body (with unwrapped bindings visible)
        for (const auto& c : node->children) {
            if (c && c->kind == "scope") lowerStmt(c);
        }

        namedValues_ = std::move(savedNamed);
        return;
    }

    if (first && first->kind == "CHAR(63)" && node->children.size() >= 2 && node->children[1] && node->children[1]->kind == "CHAR(40)") {
        // Try cast: ? (cast_stmt_list) { scope } [: { scope }]
        // For each cast_stmt: expr -> Type
        //   Evaluate expr → pointer, load type_id from object header (offset 0)
        //   Compare against target type hash; if match, bind and execute scope
        // If no cast matched and else scope exists, execute else scope
        AstPtr castList = findChild(node, "cast_stmt_list");
        AstPtr bodyScope = nullptr;
        AstPtr elseScope = nullptr;
        for (const auto& c : node->children) {
            if (c && c->kind == "scope") {
                if (!bodyScope) bodyScope = c;
                else elseScope = c;
            }
        }

        auto savedNamed = namedValues_;
        bool matched = false;

        if (castList) {
            for (const auto& cs : castList->children) {
                if (!cs || cs->kind != "cast_stmt") continue;

                // Find expr and type in cast_stmt
                AstPtr castExpr = nullptr;
                AstPtr castType = nullptr;
                for (const auto& cc : cs->children) {
                    if (cc && cc->kind == "expr" && !castExpr) castExpr = cc;
                    if (cc && (cc->kind == "type" || cc->kind == "base_type" || cc->kind == "complex_type") && !castType) castType = cc;
                }
                if (!castExpr || !castType) continue;

                // Get target type name from type node chain
                std::string targetTypeName;
                AstPtr typeNode = castType;
                while (typeNode && (typeNode->kind == "type" || typeNode->kind == "base_type" || typeNode->kind == "complex_type")) {
                    if (!typeNode->children.empty()) typeNode = typeNode->children[0];
                    else break;
                }
                if (typeNode && typeNode->kind == "IDENTIFIER") {
                    targetTypeName = typeNode->text;
                }
                if (targetTypeName.empty()) continue;

                uint64_t targetTypeId = std::hash<std::string>{}(targetTypeName);

                // Get identifier name to bind (from the expr, e.g., x -> Derived binds x)
                std::string bindName;
                if (castExpr->children.size() == 1 && castExpr->children[0] && castExpr->children[0]->kind == "IDENTIFIER") {
                    bindName = castExpr->children[0]->text;
                }

                llvm::Function* fn = builder_.GetInsertBlock()->getParent();
                llvm::BasicBlock* endBB = llvm::BasicBlock::Create(context_, "cast_end", fn);
                llvm::BasicBlock* matchBB = llvm::BasicBlock::Create(context_, "cast_match", fn);
                llvm::BasicBlock* nextBB = llvm::BasicBlock::Create(context_, "cast_next", fn);

                // Evaluate expression → pointer value
                llvm::Value* ptrVal = lowerExpr(castExpr);
                if (!ptrVal) continue;

                // Load type_id from object header (offset 0)
                llvm::Value* ptr = builder_.CreateIntToPtr(ptrVal, builder_.getPtrTy(), "cast_ptr");
                llvm::Value* typeIdSlot = builder_.CreateGEP(builder_.getInt64Ty(), ptr, builder_.getInt64(0), "cast_typeid_slot");
                llvm::Value* objTypeId = builder_.CreateLoad(builder_.getInt64Ty(), typeIdSlot, "cast_obj_typeid");

                // Compare against target type hash
                llvm::Value* cond = builder_.CreateICmpEQ(objTypeId, builder_.getInt64(targetTypeId), "cast_cond");
                builder_.CreateCondBr(cond, matchBB, nextBB);

                // Match block: bind and execute body scope, then jump to end
                builder_.SetInsertPoint(matchBB);
                if (!bindName.empty()) {
                    llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, bindName, builder_.getInt64Ty());
                    builder_.CreateStore(ptrVal, alloca);
                    namedValues_[bindName] = alloca;
                }
                if (bodyScope) lowerStmt(bodyScope);
                matched = true;
                if (!builder_.GetInsertBlock()->getTerminator()) {
                    builder_.CreateBr(endBB);
                }

                // No match: fall through to next cast_stmt
                builder_.SetInsertPoint(nextBB);
            }
        }

        // If no match and else scope exists, execute it
        if (!matched && elseScope) {
            lowerStmt(elseScope);
        }

        namedValues_ = std::move(savedNamed);
        return;
    }

    if (first && first->kind == "CHAR(36)") {
        bool isFor = false;
        for (const auto& c : node->children) {
            if (c && c->kind == "IDENTIFIER") { isFor = true; break; }
        }
        if (isFor) {
            AstPtr idNode = nullptr;
            AstPtr exprNode = nullptr;
            for (const auto& c : node->children) {
                if (c && c->kind == "IDENTIFIER" && !idNode) idNode = c;
                if (c && c->kind == "expr" && !exprNode) exprNode = c;
            }
            llvm::Value* rangeVal = exprNode ? lowerExpr(exprNode) : nullptr;
            if (!rangeVal) return;
            llvm::Function* fn = builder_.GetInsertBlock()->getParent();
            llvm::BasicBlock* loopBB = llvm::BasicBlock::Create(context_, "forloop", fn);
            llvm::BasicBlock* bodyBB = llvm::BasicBlock::Create(context_, "forbody", fn);
            llvm::BasicBlock* endBB = llvm::BasicBlock::Create(context_, "forend", fn);
            llvm::Value* dataPtr = builder_.CreateIntToPtr(rangeVal, builder_.getPtrTy(), "forarr");
            llvm::Value* lenSlot = builder_.CreateGEP(builder_.getInt64Ty(), dataPtr, builder_.getInt64(-1), "forlen");
            llvm::Value* len = builder_.CreateLoad(builder_.getInt64Ty(), lenSlot, "forlenval");
            llvm::AllocaInst* counter = createEntryBlockAlloca(fn, "__fori", builder_.getInt64Ty());
            builder_.CreateStore(builder_.getInt64(0), counter);
            llvm::BasicBlock* contBB = bodyBB;
            llvm::BasicBlock* breakBB = endBB;
            breakStack_.push_back(breakBB);
            continueStack_.push_back(contBB);
            builder_.CreateBr(loopBB);
            builder_.SetInsertPoint(loopBB);
            llvm::Value* i = builder_.CreateLoad(builder_.getInt64Ty(), counter, "fori");
            llvm::Value* cond = builder_.CreateICmpSLT(i, len, "forcond");
            builder_.CreateCondBr(cond, bodyBB, endBB);
            builder_.SetInsertPoint(bodyBB);
            llvm::Value* slot = builder_.CreateGEP(builder_.getInt64Ty(), dataPtr, i, "forslot");
            llvm::Value* val = builder_.CreateLoad(builder_.getInt64Ty(), slot, "forval");
            if (idNode) {
                llvm::AllocaInst* varAlloca = createEntryBlockAlloca(fn, idNode->text, builder_.getInt64Ty());
                builder_.CreateStore(val, varAlloca);
                namedValues_[idNode->text] = varAlloca;
            }
            for (const auto& c : node->children) {
                if (c && c->kind == "scope") lowerStmt(c);
            }
            llvm::Value* i2 = builder_.CreateLoad(builder_.getInt64Ty(), counter, "fori2");
            llvm::Value* i3 = builder_.CreateAdd(i2, builder_.getInt64(1), "fori3");
            builder_.CreateStore(i3, counter);
            builder_.CreateBr(loopBB);
            builder_.SetInsertPoint(endBB);
            breakStack_.pop_back();
            continueStack_.pop_back();
            return;
        } else {
            llvm::Function* fn = builder_.GetInsertBlock()->getParent();
            llvm::BasicBlock* loopBB = llvm::BasicBlock::Create(context_, "loop", fn);
            llvm::BasicBlock* loopEndBB = llvm::BasicBlock::Create(context_, "loopend", fn);
            // Identify condition expression (don't evaluate yet — evaluate inside loopBB).
            AstPtr condExpr = nullptr;
            for (const auto& c : node->children) {
                if (c && c->kind == "expr") { condExpr = c; break; }
            }
            builder_.CreateBr(loopBB);
            builder_.SetInsertPoint(loopBB);
                // Re-evaluate condition fresh every iteration inside condition block.
                llvm::Value* loopCond = condExpr ? lowerExpr(condExpr) : builder_.getInt64(1);
                if (loopCond->getType()->isIntegerTy(1)) {
                    // already i1 from comparison operators
                } else {
                    loopCond = builder_.CreateICmpNE(loopCond, builder_.getInt64(0), "loopcond");
                }
                llvm::BasicBlock* bodyBB = llvm::BasicBlock::Create(context_, "loopbody", fn);
                builder_.CreateCondBr(loopCond, bodyBB, loopEndBB);
            builder_.SetInsertPoint(bodyBB);
            llvm::BasicBlock* contBB = bodyBB;
            llvm::BasicBlock* breakBB = loopEndBB;
            breakStack_.push_back(breakBB);
            continueStack_.push_back(contBB);
            for (const auto& c : node->children) {
                if (c && c->kind == "scope") lowerStmt(c);
            }
            builder_.CreateBr(loopBB);
            builder_.SetInsertPoint(loopEndBB);
            breakStack_.pop_back();
            continueStack_.pop_back();
            return;
        }
    }

    if (first && first->kind == "BREAK") {
        if (!breakStack_.empty()) {
            builder_.CreateBr(breakStack_.back());
        }
        return;
    }

    if (first && first->kind == "CONTINUE") {
        if (!continueStack_.empty()) {
            builder_.CreateBr(continueStack_.back());
        }
        return;
    }

    for (const auto& c : node->children) {
        if (c && c->kind == "expr") {
            llvm::Value* v = lowerExpr(c);
            if (v) {
                if (auto* gv = module_->getGlobalVariable("__at_last_value")) {
                    builder_.CreateStore(v, gv);
                }
            }
        }
    }
    return;
}

//------------------------------------------------------------------------------
// Template meta functions, classes
//------------------------------------------------------------------------------

llvm::Function* CodeGenLower::emitTemplateMetaFunc(const std::string& name, const AstPtr& tmplNode) {
    llvm::BasicBlock* savedBB = builder_.GetInsertBlock();
    AstPtr tpNode = findChild(tmplNode, "template_arg_declare_list");
    unsigned numTmplParams = 0;
    if (tpNode) {
        for (const auto& p : tpNode->children) {
            if (p && p->kind == "IDENTIFIER") ++numTmplParams;
        }
    }

    AstPtr funcExpr = nullptr;
    // @ can be a direct child of anonymous_template (CHAR(64)) or wrapped in expr
    for (const auto& c : tmplNode->children) {
        if (c && c->text == "@") {
            funcExpr = tmplNode;  // Use tmplNode directly as the funcExpr
            break;
        }
        if (c && c->kind == "expr") {
            if (!c->children.empty() && c->children[0] && c->children[0]->text == "@") {
                funcExpr = c;
                break;
            }
        }
    }
    if (!funcExpr && tmplNode->kind == "expr" && !tmplNode->children.empty() &&
        tmplNode->children[0] && tmplNode->children[0]->text == "@") {
        funcExpr = tmplNode;
    }
    if (!funcExpr) {
        if (savedBB) builder_.SetInsertPoint(savedBB);
        return nullptr;
    }

    AstPtr paramsNode = findChild(funcExpr, "func_arg_declare_list");
    std::vector<llvm::Type*> paramTys;
    std::vector<std::string> paramNames;
    if (paramsNode) {
        for (const auto& p : paramsNode->children) {
            if (!p || p->kind != "func_arg_declare") continue;
            if (!p->children.empty() && p->children[0] && p->children[0]->kind == "IDENTIFIER") {
                paramNames.push_back(p->children[0]->text);
                paramTys.push_back(builder_.getInt64Ty());
            }
        }
    }

    for (unsigned i = 0; i < numTmplParams; ++i) {
        paramTys.push_back(builder_.getInt8PtrTy());
        paramNames.push_back("T" + std::to_string(i) + "_rtti");
    }

    llvm::FunctionType* ft = llvm::FunctionType::get(builder_.getInt64Ty(), paramTys, false);
    // Template meta functions are emitted as <name>_meta ELF symbols,
    // matching elfSymbolNameFor() in sig_bridge.cpp
    // Regular functions (no template params) use just <name>.
    std::string mangledName = numTmplParams > 0 ? name + "_meta" : name;
    if (!modulePrefix_.empty()) mangledName = modulePrefix_ + "_" + mangledName;
    llvm::Function* fn = llvm::Function::Create(ft, llvm::Function::ExternalLinkage, mangledName, module_.get());
    llvm::BasicBlock* bb = llvm::BasicBlock::Create(context_, "entry", fn);
    builder_.SetInsertPoint(bb);

    unsigned argIdx = 0;
    for (auto& arg : fn->args()) {
        arg.setName(paramNames[argIdx]);
        llvm::AllocaInst* alloca = createEntryBlockAlloca(fn, paramNames[argIdx], arg.getType());
        builder_.CreateStore(&arg, alloca);
        namedValues_[paramNames[argIdx]] = alloca;
        ++argIdx;
    }

    AstPtr bodyNode = findChild(funcExpr, "scope");
    if (bodyNode) {
        lowerStmt(bodyNode);
    }

    if (!builder_.GetInsertBlock()->getTerminator()) {
        builder_.CreateRet(builder_.getInt64(0));
    }
    currentFunction_ = nullptr;
    if (savedBB) builder_.SetInsertPoint(savedBB);
    return fn;
}

llvm::Value* CodeGenLower::emitClosure(const std::string& fname, const AstPtr& funcExpr,
                                        const std::vector<std::string>& capturedNames,
                                        const std::vector<llvm::Value*>& capturedValues) {
    // Emit the inner function: (closure_ptr, user_params...) -> i64
    // The closure_ptr is always the first argument; captured values are
    // extracted from it via GEP inside the function body.

    llvm::BasicBlock* savedBB = builder_.GetInsertBlock();

    AstPtr paramsNode = findChild(funcExpr, "func_arg_declare_list");
    std::vector<llvm::Type*> paramTys;
    std::vector<std::string> paramNames;
    if (paramsNode) {
        for (const auto& p : paramsNode->children) {
            if (!p || p->kind != "func_arg_declare") continue;
            if (!p->children.empty() && p->children[0] && p->children[0]->kind == "IDENTIFIER") {
                paramNames.push_back(p->children[0]->text);
                paramTys.push_back(builder_.getInt64Ty());
            }
        }
    }

    // Inner function signature: (closure_ptr i64, user_params...) -> i64
    std::vector<llvm::Type*> innerParamTys;
    innerParamTys.push_back(builder_.getInt64Ty()); // closure_ptr
    innerParamTys.insert(innerParamTys.end(), paramTys.begin(), paramTys.end());

    std::string innerName = fname + "_closure_inner";
    llvm::FunctionType* innerFT = llvm::FunctionType::get(builder_.getInt64Ty(), innerParamTys, false);
    llvm::Function* innerFn = llvm::Function::Create(innerFT, llvm::Function::ExternalLinkage, innerName, module_.get());
    llvm::BasicBlock* innerBB = llvm::BasicBlock::Create(context_, "entry", innerFn);
    builder_.SetInsertPoint(innerBB);
    currentFunction_ = innerFn;

    // Save existing namedValues_ for param names so we don't leak
    // inner-function parameters into the outer scope.
    std::map<std::string, llvm::Value*> savedParamVals;
    for (const auto& pn : paramNames) {
        auto nit = namedValues_.find(pn);
        if (nit != namedValues_.end())
            savedParamVals[pn] = nit->second;
    }

    // Inner function args: arg 0 = closure_ptr, args 1..N = user params
    unsigned innerArgIdx = 0;
    for (auto& arg : innerFn->args()) {
        std::string argName = (innerArgIdx == 0) ? "closure_ptr" : paramNames[innerArgIdx - 1];
        arg.setName(argName);
        llvm::AllocaInst* alloca = createEntryBlockAlloca(innerFn, argName, arg.getType());
        builder_.CreateStore(&arg, alloca);
        namedValues_[argName] = alloca;
        ++innerArgIdx;
    }

    // Set up captured variable names so body can reference them via closure_ptr.
    // For capture-by-reference, load the address (i64) from each closure field
    // into an alloca for the captured var name, and record the closure field
    // offset so lowerExpr/lowerStmt can do direct address-based access.
    for (size_t i = 0; i < capturedNames.size(); ++i) {
        llvm::Value* closurePtrArg = &*innerFn->arg_begin(); // arg 0 = closure_ptr
        llvm::Value* closurePtrCast = builder_.CreateBitCast(closurePtrArg, builder_.getInt8PtrTy(), "closure_ptr_cast");
        llvm::Value* fieldPtr = builder_.CreateGEP(builder_.getInt64Ty(), closurePtrCast,
                                                   builder_.getInt64((int64_t)(i + 1)), "cap_field_" + capturedNames[i]);
        llvm::Value* addr_val = builder_.CreateLoad(builder_.getInt64Ty(), fieldPtr, capturedNames[i] + "_addr");

        // Create an alloca for this captured var so the body can load/store normally.
        // The alloca holds the address (ptrtoint of the captured variable's alloca).
        llvm::AllocaInst* capAlloca = createEntryBlockAlloca(innerFn, capturedNames[i], builder_.getInt64Ty());
        builder_.CreateStore(addr_val, capAlloca);
        namedValues_[capturedNames[i]] = capAlloca;

        // Record closure field offset for lowerExpr/lowerStmt captured-var access.
        capturedVarOffsets_[capturedNames[i]] = i + 1;
    }

    // Lower the body
    AstPtr bodyNode = findChild(funcExpr, "scope");
    if (bodyNode) {
        lowerStmt(bodyNode);
    }

    if (!builder_.GetInsertBlock()->getTerminator()) {
        builder_.CreateRet(builder_.getInt64(0));
    }
    currentFunction_ = nullptr;

    // Restore namedValues_ entries that we overwrote for captured vars
    // (they were allocas holding addresses, so we just remove them)
    for (const auto& name : capturedNames) {
        namedValues_.erase(name);
    }
    namedValues_.erase("closure_ptr");

    // Restore saved namedValues_ entries for inner-function param names.
    // Remove params that didn't exist before; restore those that did.
    for (const auto& kv : savedParamVals)
        namedValues_[kv.first] = kv.second;
    for (const auto& pn : paramNames) {
        if (savedParamVals.find(pn) == savedParamVals.end())
            namedValues_.erase(pn);
    }

    // Clear captured var offset map so outer scope doesn't accidentally
    // use closure-based access for these variables.
    for (const auto& name : capturedNames) {
        capturedVarOffsets_.erase(name);
    }

    if (savedBB) builder_.SetInsertPoint(savedBB);

    // --- Allocate closure struct at the call site ---
    // Layout: offset 0 = fn_ptr, offset 1..N = captured values
    uint32_t numCaptured = static_cast<uint32_t>(capturedValues.size());
    llvm::Value* size = builder_.getInt64((numCaptured + 1) * 8);

    llvm::Function* mallocFn = module_->getFunction("at_malloc");
    if (!mallocFn) {
        llvm::FunctionType* mallocType = llvm::FunctionType::get(builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
        mallocFn = llvm::Function::Create(mallocType, llvm::Function::ExternalLinkage, "at_malloc", module_.get());
    }
    llvm::Value* rawPtr = builder_.CreateCall(mallocFn, {size}, "closure_ptr_raw");
    llvm::Value* closurePtr = builder_.CreateBitCast(rawPtr, builder_.getInt8PtrTy(), "closure_ptr");

    // Store fn_ptr at offset 0
    llvm::Value* fnPtrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(0), "closure_fn_slot");
    builder_.CreateStore(builder_.CreatePtrToInt(innerFn, builder_.getInt64Ty()), fnPtrSlot);

    // Store captured values at offsets 1..N
    for (uint32_t i = 0; i < numCaptured; ++i) {
        llvm::Value* capSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr,
                                                   builder_.getInt64((int64_t)(i + 1)), "closure_cap_" + std::to_string(i));
        builder_.CreateStore(capturedValues[i], capSlot);
    }

    // Return closure pointer as i64
    return builder_.CreatePtrToInt(closurePtr, builder_.getInt64Ty(), "closure_int");
}

llvm::Function* CodeGenLower::emitFunction(const std::string& name, const AstPtr& funcExpr) {
    (void)name; (void)funcExpr;
    return nullptr;
}

llvm::Function* CodeGenLower::emitClass(const std::string& name, const AstPtr& classNode) {
    std::vector<std::string> fieldNames;
    AstPtr paramsNode = findChild(classNode, "func_arg_declare_list");
    if (paramsNode) {
        for (const auto& p : paramsNode->children) {
            if (!p || p->kind != "func_arg_declare") continue;
            if (!p->children.empty() && p->children[0] && p->children[0]->kind == "IDENTIFIER")
                fieldNames.push_back(p->children[0]->text);
        }
    }

    for (const auto& c : classNode->children) {
        if (c && c->kind == "scope") {
            for (const auto& s : c->children) {
                if (s && s->kind == "stmt" && !s->children.empty() &&
                    s->children[0] && s->children[0]->kind == "IDENTIFIER" &&
                    s->children.size() >= 2 && s->children[1] && s->children[1]->kind == "declare") {
                    fieldNames.push_back(s->children[0]->text);
                }
            }
        }
    }
    classFieldNames_[name] = fieldNames;

    size_t numFields = fieldNames.size();

    // Object layout: offset 0 = type_id (i64), offset 1+ = fields
    std::vector<llvm::Type*> memberTys;
    memberTys.push_back(builder_.getInt64Ty()); // type_id at offset 0
    for (size_t i = 0; i < numFields; ++i) memberTys.push_back(builder_.getInt64Ty());
    llvm::StructType* structTy = llvm::StructType::create(context_, memberTys, name + "_struct");
    classStructTypes_[name] = structTy;

    // Emit TypeInfo global for downcasting:
    // @TypeInfo_ClassName = constant { i8*, i64 } { parent_type_info_ptr, byte_offset_within_parent }
    {
        std::string tiName = "@TypeInfo_" + name;
        if (!module_->getNamedGlobal(tiName)) {
            llvm::StructType* tiStructTy = llvm::StructType::get(context_, {builder_.getInt8PtrTy(), builder_.getInt64Ty()});
            // Find parent class (if this class extends another)
            llvm::Constant* parentPtr = llvm::ConstantPointerNull::get(builder_.getInt8PtrTy());
            llvm::Constant* offsetVal = llvm::ConstantInt::get(builder_.getInt64Ty(), 0);
            llvm::Constant* tiInit = llvm::ConstantStruct::get(tiStructTy, {parentPtr, offsetVal});
            auto* tiGv = new llvm::GlobalVariable(*module_, tiStructTy, true,
                llvm::GlobalValue::PrivateLinkage, tiInit, tiName);
            tiGv->setSection("at.typeinfo");
            tiGv->setAlignment(llvm::Align(8));
        }
    }

    std::vector<llvm::Type*> paramTys;
    for (size_t i = 0; i < numFields; ++i) paramTys.push_back(builder_.getInt64Ty());
    llvm::FunctionType* ctorFT = llvm::FunctionType::get(builder_.getInt64Ty(), paramTys, false);
    std::string ctorName = mangleName(name);
    llvm::Function* ctor = llvm::Function::Create(ctorFT, llvm::Function::ExternalLinkage, ctorName, module_.get());
    llvm::BasicBlock* bb = llvm::BasicBlock::Create(context_, "entry", ctor);
    builder_.SetInsertPoint(bb);
    currentFunction_ = ctor;

    // Size = (numFields + 1) * 8 (type_id + fields)
    llvm::Value* size = builder_.getInt64((numFields + 1) * 8);
    llvm::Function* mallocFn = module_->getFunction("at_malloc");
    if (!mallocFn) {
        llvm::FunctionType* mallocType = llvm::FunctionType::get(builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
        mallocFn = llvm::Function::Create(mallocType, llvm::Function::ExternalLinkage, "at_malloc", module_.get());
    }
    llvm::Value* rawPtr = builder_.CreateCall(mallocFn, {size}, "objptr");
    llvm::Value* objPtr = builder_.CreateBitCast(rawPtr, builder_.getPtrTy(), "obj");

    // Store type_id at offset 0
    uint64_t typeId = std::hash<std::string>{}(name);
    llvm::Value* typeIdSlot = builder_.CreateGEP(builder_.getInt64Ty(), objPtr, builder_.getInt64(0), "typeid_slot");
    builder_.CreateStore(builder_.getInt64(typeId), typeIdSlot);

    // Store fields at offset 1+
    unsigned argIdx = 0;
    for (size_t i = 0; i < numFields; ++i) {
        llvm::Value* fieldPtr = builder_.CreateGEP(builder_.getInt64Ty(), objPtr, builder_.getInt64((int64_t)(i + 1)), "fieldptr");
        llvm::Value* val = nullptr;
        if (argIdx < ctor->arg_size()) {
            val = &*std::next(ctor->arg_begin(), argIdx);
        } else {
            val = builder_.getInt64(0);
        }
        builder_.CreateStore(val, fieldPtr);
        ++argIdx;
    }
    builder_.CreateRet(builder_.CreatePtrToInt(objPtr, builder_.getInt64Ty(), "objint"));
    functions_[ctorName] = ctor;
    return ctor;
}

llvm::Type* CodeGenLower::llvmTypeForAst(const AstPtr& typeNode) {
    (void)typeNode;
    return builder_.getInt64Ty();
}

llvm::Constant* CodeGenLower::getRttiForType(const AstPtr& typeNode) {
    (void)typeNode;
    return nullptr;
}

void CodeGenLower::addImportedModuleExports(const std::string& modName,
                                             const std::vector<std::string>& fnNames) {
    importedModuleExports_[modName] = fnNames;
}

llvm::GlobalVariable* CodeGenLower::emitModuleDescriptor(
        const std::string& modName, const std::vector<std::string>& fnNames) {
    // Check if descriptor already exists
    auto it = moduleDescriptorGlobals_.find(modName);
    if (it != moduleDescriptorGlobals_.end()) return it->second;

    std::string descName = "@module_" + modName + "_desc";

    // Build struct type: { i64*, i64*, ... } - one pointer per exported function
    std::vector<llvm::Type*> memberTys;
    for (size_t i = 0; i < fnNames.size(); ++i) {
        memberTys.push_back(builder_.getInt8PtrTy());
    }
    llvm::StructType* descStructTy = llvm::StructType::get(context_, memberTys);

    // Build initializer: struct of function pointers
    std::vector<llvm::Constant*> ptrConsts;
    for (const auto& fnName : fnNames) {
        // Declare the function as external (will be resolved by JIT at runtime)
        llvm::FunctionType* fnTy = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* fn = llvm::Function::Create(fnTy, llvm::Function::ExternalLinkage, fnName, module_.get());
        ptrConsts.push_back(static_cast<llvm::Constant*>(fn));
    }

    llvm::Constant* init = llvm::ConstantStruct::get(descStructTy, ptrConsts);

    auto* gv = new llvm::GlobalVariable(*module_, descStructTy, true,
        llvm::GlobalValue::PrivateLinkage, init, descName);
    gv->setAlignment(llvm::Align(8));

    moduleDescriptorGlobals_[modName] = gv;
    return gv;
}

llvm::GlobalVariable* CodeGenLower::getOrCreateModuleDescriptor(const std::string& modName) {
    auto it = moduleDescriptorGlobals_.find(modName);
    if (it != moduleDescriptorGlobals_.end()) return it->second;

    auto eit = importedModuleExports_.find(modName);
    if (eit == importedModuleExports_.end()) return nullptr;

    return emitModuleDescriptor(modName, eit->second);
}

} // namespace at
