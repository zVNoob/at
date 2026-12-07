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

llvm::AllocaInst* CodeGenLower::createEntryBlockAlloca(llvm::Function* function,
                                                       const std::string& varName,
                                                       llvm::Type* type) {
    llvm::IRBuilder<> tmpBuilder(&function->getEntryBlock(),
                                 function->getEntryBlock().begin());
    return tmpBuilder.CreateAlloca(type, nullptr, varName);
}

void CodeGenLower::resetModuleState() {
    classStructTypes_.clear();
    functions_.clear();
    namedValues_.clear();
    scopeStack_.clear();
    currentFunction_ = nullptr;
    capturedVarOffsets_.clear();
    moduleDescriptorGlobals_.clear();
}

void CodeGenLower::declareRuntimeOps(bool isMainModule) {
    auto declareFn = [&](const std::string& name, llvm::Type* retTy,
                          std::initializer_list<llvm::Type*> paramTys) {
        if (module_->getFunction(name)) return;
        std::vector<llvm::Type*> params(paramTys);
        llvm::FunctionType* ft = llvm::FunctionType::get(retTy, params, false);
        llvm::Function::Create(ft, llvm::Function::ExternalLinkage, name, module_.get());
    };

    declareFn("at_malloc", builder_.getPtrTy(), {builder_.getInt64Ty()});
    declareFn("at_free", builder_.getVoidTy(), {builder_.getPtrTy()});
    declareFn("at_print_int", builder_.getVoidTy(), {builder_.getInt64Ty()});
    declareFn("at_print_dec", builder_.getVoidTy(), {builder_.getDoubleTy()});
    declareFn("at_print_str", builder_.getVoidTy(), {builder_.getInt8PtrTy()});
    declareFn("at_read_int", builder_.getInt64Ty(), {});
    declareFn("at_read_dec", builder_.getDoubleTy(), {});
    declareFn("at_str_len", builder_.getInt64Ty(), {builder_.getInt8PtrTy()});
    declareFn("at_str_concat", builder_.getInt8PtrTy(),
              {builder_.getInt8PtrTy(), builder_.getInt8PtrTy()});
    declareFn("at_str_substr", builder_.getInt8PtrTy(),
              {builder_.getInt8PtrTy(), builder_.getInt64Ty(), builder_.getInt64Ty()});

    if (isMainModule) {
        new llvm::GlobalVariable(
            *module_, builder_.getInt64Ty(), false,
            llvm::GlobalValue::ExternalLinkage,
            llvm::ConstantInt::get(module_->getContext(), llvm::APInt(64, 0)),
            "__at_last_value");
        // Type flag for __at_last_value: 0=unset, 1=int, 2=decimal
        new llvm::GlobalVariable(
            *module_, builder_.getInt8Ty(), false,
            llvm::GlobalValue::ExternalLinkage,
            llvm::ConstantInt::get(module_->getContext(), llvm::APInt(8, 0)),
            "__at_last_value_type");
    }
}

void CodeGenLower::pushScope() {
    scopeStack_.emplace_back();
}

void CodeGenLower::popScope() {
    if (!scopeStack_.empty()) {
        auto& scope = scopeStack_.back();
        for (const auto& kv : scope) {
            namedValues_.erase(kv.first);
        }
        scopeStack_.pop_back();
    }
}

void CodeGenLower::setNamedValue(const std::string& name, llvm::Value* val) {
    namedValues_[name] = val;
    if (!scopeStack_.empty()) {
        scopeStack_.back()[name] = val;
    }
}

llvm::Value* CodeGenLower::getNamedValue(const std::string& name) const {
    auto it = namedValues_.find(name);
    if (it != namedValues_.end()) return it->second;
    return nullptr;
}

void CodeGenLower::collectStmts(const AstPtr& node, std::vector<AstPtr>& out) {
    if (!node) return;
    if (node->kind == "scope" || node->kind == "start") {
        for (const auto& c : node->children) collectStmts(c, out);
        return;
    }
    out.push_back(node);
}

llvm::Type* CodeGenLower::llvmTypeForBinSigType(const BinSigType& bt) {
    switch (bt.tag) {
    case BinSigType::Prim:
        switch (bt.primKind) {
        case BinSigType::PInt:
            return builder_.getInt64Ty();
        case BinSigType::PDecimal:
            return builder_.getDoubleTy();
        case BinSigType::PString:
        case BinSigType::PPtr:
            return builder_.getInt8PtrTy();
        case BinSigType::PVoid:
            return builder_.getVoidTy();
        default:
            return builder_.getInt64Ty();
        }
    case BinSigType::Ptr:
    case BinSigType::Ref:
        return builder_.getInt8PtrTy();
    case BinSigType::Variant:
        // Variant: { i32 tag, i8* payload } — heap-boxed tagged union
        return llvm::StructType::get(context_, {builder_.getInt32Ty(), builder_.getInt8PtrTy()});
    default:
        return builder_.getInt64Ty();
    }
}

llvm::Value* CodeGenLower::boxVariableForCapture(const std::string& name) {
    // If already boxed, reuse existing cell pointer (capture-by-reference).
    auto bit = boxedVarTypes_.find(name);
    if (bit != boxedVarTypes_.end()) {
        auto nvIt = namedValues_.find(name);
        if (nvIt != namedValues_.end()) {
            return builder_.CreatePtrToInt(nvIt->second, builder_.getInt64Ty(), name + "_cell_addr");
        }
    }

    // Not boxed yet — allocate a new cell and move the variable's value into it.
    llvm::Function* fn = builder_.GetInsertBlock()->getParent();
    llvm::AllocaInst* alloca = nullptr;
    auto nvIt = namedValues_.find(name);
    if (nvIt != namedValues_.end())
        alloca = llvm::dyn_cast<llvm::AllocaInst>(nvIt->second);
    llvm::Type* cellTy = alloca ? alloca->getAllocatedType() : builder_.getInt64Ty();

    llvm::Value* cellSize = builder_.getInt64(8);
    llvm::Function* mallocFn = module_->getFunction("at_malloc");
    if (!mallocFn) {
        llvm::FunctionType* mallocType =
            llvm::FunctionType::get(builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
        mallocFn = llvm::Function::Create(mallocType,
                                          llvm::Function::ExternalLinkage, "at_malloc", module_.get());
    }
    llvm::Value* cellPtr = builder_.CreateCall(mallocFn, {cellSize}, name + "_cell");
    llvm::Value* val = builder_.CreateLoad(cellTy, nvIt->second, name + "_val");
    llvm::Value* cellPtrTyped =
        builder_.CreateBitCast(cellPtr, cellTy->getPointerTo(), name + "_cell_typed");
    builder_.CreateStore(val, cellPtrTyped);
    namedValues_[name] = cellPtrTyped;
    boxedVarTypes_[name] = cellTy;

    return builder_.CreatePtrToInt(cellPtr, builder_.getInt64Ty(), name + "_cell_addr");
}

bool CodeGenLower::registerVariantVar(const std::string& varName, const AstPtr& typeNode) {
    if (!typeNode) return false;

    // Recursively unwrap wrapper nodes (type / base_type / complex_type / expr)
    // to find the actual base_type node containing the enum_list.
    AstPtr baseType = typeNode;
    while (baseType && baseType->kind != "base_type") {
        bool foundChild = false;
        for (const auto& c : baseType->children) {
            if (c && (c->kind == "type" || c->kind == "base_type" ||
                      c->kind == "complex_type" || c->kind == "expr")) {
                baseType = c;
                foundChild = true;
                break;
            }
        }
        if (!foundChild) break;
    }

    if (!baseType || baseType->kind != "base_type") return false;

    // Find enum_list child
    AstPtr enumList = nullptr;
    for (const auto& c : baseType->children) {
        if (c && c->kind == "enum_list") { enumList = c; break; }
    }
    if (!enumList) return false;

    VariantVarInfo vvi;
    for (const auto& e : enumList->children) {
        if (!e || e->kind != "enum") continue;

        // enum: IDENTIFIER ':' type (typed) or IDENTIFIER (unit)
        if (e->children.size() >= 3 &&
            e->children[1] && e->children[1]->kind == "CHAR(58)") {
            // Typed member: Name: type
            std::string mname = e->children[0]->text;
            AstPtr mtypeNode = e->children[2];
            llvm::Type* mllvmTy = llvmTypeForAst(mtypeNode);
            vvi.memberNames.push_back(mname);
            vvi.memberLlvmTypes.push_back(mllvmTy);
            vvi.memberIsUnit.push_back(0);
        } else if (e->children.size() >= 1 &&
                   e->children[0] && e->children[0]->kind == "IDENTIFIER") {
            // Unit member: Name
            std::string mname = e->children[0]->text;
            vvi.memberNames.push_back(mname);
            vvi.memberLlvmTypes.push_back(builder_.getInt64Ty()); // no payload
            vvi.memberIsUnit.push_back(1);
        }
    }

    if (vvi.memberNames.empty()) return false;
    variantVarTypes_[varName] = vvi;
    return true;
}

void CodeGenLower::addImportedModuleExports(const std::string& modName,
                                             const std::vector<std::string>& fnNames) {
    importedModuleExports_[modName] = fnNames;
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
    std::string modMainName = cfg_.moduleName + "_main";

    if (isMainModule) {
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

        llvm::FunctionType* mainType = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* mainFn = llvm::Function::Create(mainType, llvm::Function::ExternalLinkage, "main", module_.get());
        llvm::BasicBlock* mainEntry = llvm::BasicBlock::Create(context_, "entry", mainFn);
        builder_.SetInsertPoint(mainEntry);
        currentFunction_ = mainFn;

        (void)initFuncs;
        builder_.CreateRet(builder_.CreateCall(modMainFn, {}, modMainName + "_call"));
        currentFunction_ = nullptr;
    } else {
        currentFunction_ = nullptr;
        llvm::FunctionType* modMainType = llvm::FunctionType::get(builder_.getInt64Ty(), false);
        llvm::Function* modMainFn = llvm::Function::Create(modMainType, llvm::Function::ExternalLinkage, initFuncName, module_.get());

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

        builder_.SetInsertPoint(initBB);
        for (const auto& c : root->children) {
            if (c && c->kind == "scope") {
                for (const auto& s : c->children) {
                    lowerStmt(s);
                }
            }
        }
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

        builder_.SetInsertPoint(cachedBB);
        llvm::Value* cached = builder_.CreateLoad(builder_.getInt64Ty(), initCache, "cached_ptr");
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateRet(cached);
        }

        currentFunction_ = nullptr;
    }

    if (savedBB) builder_.SetInsertPoint(savedBB);

    // Emit .at.sigs section
    {
        ATSigWriter writer;
        std::map<const BinSigType*, uint32_t> binTypeToIndex;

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
                idx = writer.addPrimType("", ATSigTag::PRIM_INT);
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
                idx = writer.addPointerType("", elemIdx);
                break;
            }
            case BinSigType::Future: {
                uint32_t elemIdx = 0;
                if (bt.elementType) elemIdx = registerType(*bt.elementType);
                idx = writer.addFutureType("", elemIdx);
                break;
            }
            case BinSigType::Tmpl: {
                idx = writer.addPrimType("", ATSigTag::PRIM_INT);
                break;
            }
            case BinSigType::Variant: {
                // Variant: [tag:1B][field_count:4B][member:(type_off:4B,name_len:2B,name:N)*]
                std::vector<uint32_t> memberIdxs;
                std::vector<std::string> memberNames;
                std::vector<uint8_t> memberIsUnit;
                for (size_t i = 0; i < bt.variantMembers.size(); ++i) {
                    uint32_t mIdx = ATSigTypeVariantMemberNoneTypeIndex;
                    if (bt.variantMembers[i]) {
                        mIdx = registerType(*bt.variantMembers[i]);
                    }
                    memberIdxs.push_back(mIdx);
                    memberNames.push_back(i < bt.variantMemberNames.size() ? bt.variantMemberNames[i] : "");
                    memberIsUnit.push_back(i < bt.variantMemberIsUnit.size() && bt.variantMemberIsUnit[i] ? 1 : 0);
                }
                idx = writer.addVariantType("", static_cast<uint32_t>(bt.variantMembers.size()),
                                           memberIdxs, memberNames, memberIsUnit);
                break;
            }
            }
            binTypeToIndex[key] = idx;
            return idx;
        };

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

            uint32_t ctorIdx = 0;
            uint32_t classIdx = writer.addClassType(className, ctorIdx, {}, sigFields);
            classNameToTypeIdx[className] = classIdx;
        }

        std::string mainSym = cfg_.moduleName + "_main";
        uint32_t mainTypeIdx = 0;
        bool mainFound = false;
        for (const auto& d : sigs_) {
            if (d.kind == BinSigDecl::Fn && d.isClosure) {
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
                uint32_t retIdx = 0;
                if (d.returnType.tag != BinSigType::Prim || d.returnType.primKind != BinSigType::PUnknown) {
                    retIdx = registerType(d.returnType);
                }
                std::vector<uint32_t> paramIdxs;
                for (const auto& p : d.params) {
                    paramIdxs.push_back(registerType(*p.second));
                }
                uint32_t funcTypeIdx = writer.addFuncType(d.name, retIdx, paramIdxs);
                writer.add_decl(d.name, ATSigFlag::PUBLIC, funcTypeIdx);
                if (d.name == mainSym) {
                    mainTypeIdx = funcTypeIdx;
                    mainFound = true;
                }
            } else if (d.kind == BinSigDecl::Meta) {
                std::vector<uint32_t> placeholderIdxs;
                for (int i = 0; i < (int)d.templateParams.size(); ++i) {
                    placeholderIdxs.push_back(writer.addPlaceholderType("", {}));
                }
                std::vector<uint32_t> paramTypeIdxs;
                for (const auto& p : d.params) {
                    uint32_t tIdx = static_cast<uint32_t>(-1);
                    if (p.second->tag == BinSigType::Named) {
                        for (size_t ti = 0; ti < d.templateParams.size(); ++ti) {
                            if (p.second->name == d.templateParams[ti]) {
                                tIdx = placeholderIdxs[ti];
                                break;
                            }
                        }
                    }
                    if (tIdx == static_cast<uint32_t>(-1)) {
                        tIdx = registerType(*p.second);
                    }
                    paramTypeIdxs.push_back(tIdx);
                }
                uint32_t retIdx = static_cast<uint32_t>(-1);
                if (d.returnType.tag == BinSigType::Named) {
                    for (size_t ti = 0; ti < d.templateParams.size(); ++ti) {
                        if (d.returnType.name == d.templateParams[ti]) {
                            retIdx = placeholderIdxs[ti];
                            break;
                        }
                    }
                }
                if (retIdx == static_cast<uint32_t>(-1)) {
                    if (d.returnType.tag != BinSigType::Prim || d.returnType.primKind != BinSigType::PUnknown) {
                        retIdx = registerType(d.returnType);
                    } else {
                        retIdx = 0; // PUnknown → type index 0 (TEMPLATE_PLACEHOLDER)
                    }
                }
                uint32_t funcTypeIdx = writer.addFuncType("", retIdx, paramTypeIdxs);
                std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> emptyFields;
                uint32_t tmplTypeIdx = writer.addTemplateType(
                    "", funcTypeIdx, placeholderIdxs, emptyFields);
                writer.add_decl(d.name, ATSigFlag::PUBLIC, tmplTypeIdx);
            } else if (d.kind == BinSigDecl::Alias) {
                uint32_t targetIdx = registerType(d.aliasTarget);
                writer.add_decl(d.name, ATSigFlag::ALIAS, targetIdx);
            } else if (d.kind == BinSigDecl::Class) {
                auto it = classNameToTypeIdx.find(d.name);
                if (it != classNameToTypeIdx.end()) {
                    writer.add_decl(d.name, ATSigFlag::PUBLIC, it->second);
                }
            }
        }

        if (!mainFound) {
            uint32_t intIdx = writer.addPrimType("", ATSigTag::PRIM_INT);
            mainTypeIdx = writer.addFuncType(mainSym, intIdx, {});
        }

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

} // namespace at
