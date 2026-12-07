#include "codegen_lower.h"

namespace at {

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

        AstPtr initNode = nullptr;
        for (size_t i = 0; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "CHAR(61)" &&
                i + 1 < node->children.size()) {
                initNode = node->children[i + 1];
                break;
            }
        }

        llvm::Value* initVal = nullptr;
        if (initNode && initNode->kind == "expr") {
            initVal = lowerExpr(initNode);
        }

        llvm::Type* varType = initVal ? initVal->getType() : builder_.getInt64Ty();
        // Check if the type annotation is a variant type %{ ... }
        AstPtr typeNode = nullptr;
        if (node->children.size() >= 3 && node->children[2] && node->children[2]->kind == "type") {
            typeNode = node->children[2];
        }
        if (typeNode && registerVariantVar(varName, typeNode)) {
            varType = llvmTypeForBinSigType(BinSigType::wrap(BinSigType::Variant, BinSigType()));
        }
        llvm::Function* fn = builder_.GetInsertBlock()->getParent();
        llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn, varName, varType);

        if (initVal) {
            builder_.CreateStore(initVal, allocaInst);
        }
        namedValues_[varName] = allocaInst;

        if (initNode && initNode->kind == "expr" && !initNode->children.empty() &&
            initNode->children[0] && initNode->children[0]->text == "@") {
            std::string fname = varName;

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
                            llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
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
                            // Determine the captured variable's type from its alloca.
                            llvm::AllocaInst* boxedAlloca =
                                llvm::dyn_cast<llvm::AllocaInst>(it->second);
                            llvm::Type* cellTy = boxedAlloca
                                ? boxedAlloca->getAllocatedType()
                                : builder_.getInt64Ty();
                            // Load the current value using the alloca's type.
                            llvm::Value* val =
                                builder_.CreateLoad(cellTy, it->second, name + "_val");
                            // Store into the heap cell using the same type.
                            llvm::Value* cellPtrTyped =
                                builder_.CreateBitCast(cellPtr, cellTy->getPointerTo(),
                                                       name + "_cell_typed");
                            builder_.CreateStore(val, cellPtrTyped);
                            // Store the typed cell pointer so enclosing-scope reads
                            // know what type to load from the cell.
                            namedValues_[name] = cellPtrTyped;
                            boxedVarTypes_[name] = cellTy;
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
                std::map<std::string, llvm::Value*> savedCapturedVals;
                for (const auto& name : freeVarNames) {
                    auto nit = namedValues_.find(name);
                    if (nit != namedValues_.end())
                        savedCapturedVals[name] = nit->second;
                }
                llvm::Value* closurePtr = emitClosure(fname, initNode, freeVarNames, freeVarValues);
                closureCaptureCount_[fname] = numCaptured;
                closureUserParamCount_[fname] = static_cast<uint32_t>(paramNames.size());
                for (const auto& kv : savedCapturedVals)
                    namedValues_[kv.first] = kv.second;
                builder_.CreateStore(closurePtr, allocaInst);
            } else {
                llvm::Function* tmplFn = emitTemplateMetaFunc(fname, initNode);
                if (tmplFn) {
                    templateFunctions_[fname] = tmplFn;
                    namedValues_[varName] = tmplFn;
                    builder_.CreateStore(tmplFn, allocaInst);
                }
            }
        }
        return;
    }

    if (node->children.size() == 1 &&
        node->children[0] && node->children[0]->kind == "expr" &&
        node->children[0]->children.size() >= 5 &&
        node->children[0]->children[0] && node->children[0]->children[0]->kind == "IDENTIFIER" &&
        node->children[0]->children[1] && node->children[0]->children[1]->text == ":") {
        std::string varName = node->children[0]->children[0]->text;

        AstPtr initNode = nullptr;
        for (size_t i = 0; i + 1 < node->children[0]->children.size(); ++i) {
            if (node->children[0]->children[i] &&
                node->children[0]->children[i]->kind == "CHAR(61)") {
                initNode = node->children[0]->children[i + 1];
                break;
            }
        }
        llvm::Value* initVal = nullptr;
        if (initNode && initNode->kind == "expr") {
            initVal = lowerExpr(initNode);
        }

        llvm::Type* varType = initVal ? initVal->getType() : builder_.getInt64Ty();
        // Check if the type annotation is a variant type %{ ... }
        AstPtr typeNode = nullptr;
        if (node->children[0] && node->children[0]->children.size() >= 3 &&
            node->children[0]->children[2] && node->children[0]->children[2]->kind == "type") {
            typeNode = node->children[0]->children[2];
        }
        if (typeNode && registerVariantVar(varName, typeNode)) {
            varType = llvmTypeForBinSigType(BinSigType::wrap(BinSigType::Variant, BinSigType()));
        }
        llvm::Function* fn = builder_.GetInsertBlock()->getParent();
        llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn, varName, varType);

        if (initVal) {
            builder_.CreateStore(initVal, allocaInst);
        }
        namedValues_[varName] = allocaInst;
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

        auto cvoIt = capturedVarOffsets_.find(varName);
        if (cvoIt != capturedVarOffsets_.end()) {
            llvm::Value* val = lowerExpr(node->children[2]);
            if (val) {
                llvm::Value* closurePtrVal = builder_.CreateLoad(builder_.getInt64Ty(), namedValues_["closure_ptr"], "closure_ptr_cap_assign");
                llvm::Value* closurePtr = builder_.CreateIntToPtr(closurePtrVal, builder_.getPtrTy(), "closure_ptr_val_assign");
                llvm::Value* addrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(cvoIt->second), "cap_addr_slot_assign");
                llvm::Value* addr = builder_.CreateLoad(builder_.getInt64Ty(), addrSlot, "cap_addr_val_assign");
                llvm::Value* addrPtr = builder_.CreateIntToPtr(addr, builder_.getPtrTy(), "cap_ptr_assign");
                // Convert val to the cell's expected type if needed.
                // Captured cells store i64, double, or i8* depending on the variable type.
                // For simplicity, store as-is; the cell is 8 bytes which holds all types.
                builder_.CreateStore(val, addrPtr);
            }
            return;
        }

        auto it = namedValues_.find(varName);
        if (it != namedValues_.end()) {
            llvm::Value* val = lowerExpr(node->children[2]);
            if (val) {
                llvm::Value* ptr = it->second;
                llvm::Type* storeTy = nullptr;
                if (auto* alloca = llvm::dyn_cast<llvm::AllocaInst>(ptr)) {
                    storeTy = alloca->getAllocatedType();
                } else {
                    // Boxed cell: look up the type from boxedVarTypes_.
                    auto bit = boxedVarTypes_.find(varName);
                    if (bit != boxedVarTypes_.end())
                        storeTy = bit->second;
                }
                // Convert val to the storage type if needed.
                if (storeTy) {
                    if (storeTy->isDoubleTy() && !val->getType()->isDoubleTy()) {
                        val = builder_.CreateSIToFP(val, builder_.getDoubleTy(), "sitod");
                    } else if (!storeTy->isDoubleTy() && val->getType()->isDoubleTy()) {
                        val = builder_.CreateFPToSI(val, builder_.getInt64Ty(), "dtosi");
                    }
                }
                builder_.CreateStore(val, ptr);
            }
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

                auto* descGV = getOrCreateModuleDescriptor(modName);
                if (!descGV) {
                    std::cerr << "codegen: no exports for imported module '" << modName << "'\n";
                    return;
                }

                llvm::Value* descPtr = builder_.CreateBitCast(descGV, builder_.getInt8PtrTy(), "importdesc");
                llvm::Value* descInt = builder_.CreatePtrToInt(descPtr, builder_.getInt64Ty(), "importint");

                llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
                llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn2, varName, builder_.getInt64Ty());
                builder_.CreateStore(descInt, allocaInst);
                namedValues_[varName] = allocaInst;
            } else {
                AstPtr rhsExpr = node->children[2];
                if (rhsExpr && rhsExpr->kind == "expr" && !rhsExpr->children.empty() &&
                    rhsExpr->children[0] && rhsExpr->children[0]->text == "@") {
                    std::string fname = varName;

                    llvm::Function* fn3 = builder_.GetInsertBlock()->getParent();
                    llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn3, varName, builder_.getInt64Ty());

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

                    std::vector<std::string> freeVarNames;
                    std::vector<llvm::Value*> freeVarValues;
                    for (const auto& c : rhsExpr->children) {
                        if (c && c->kind == "scope") {
                            std::vector<std::string> candidates;
                            collectFreeVarCandidatesCodegen(c, candidates);
                            std::sort(candidates.begin(), candidates.end());
                            candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

                            for (const auto& name : candidates) {
                                if (paramNames.count(name)) continue;
                                auto it2 = namedValues_.find(name);
                                if (it2 != namedValues_.end()) {
                                    llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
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
                                    // Determine the captured variable's type from its alloca.
                                    llvm::AllocaInst* boxedAlloca =
                                        llvm::dyn_cast<llvm::AllocaInst>(it2->second);
                                    llvm::Type* cellTy = boxedAlloca
                                        ? boxedAlloca->getAllocatedType()
                                        : builder_.getInt64Ty();
                                    // Load the current value using the alloca's type.
                                    llvm::Value* val =
                                        builder_.CreateLoad(cellTy, it2->second, name + "_val");
                                    // Store into the heap cell using the same type.
                                    llvm::Value* cellPtrTyped =
                                        builder_.CreateBitCast(cellPtr, cellTy->getPointerTo(),
                                                               name + "_cell_typed");
                                    builder_.CreateStore(val, cellPtrTyped);
                                    // Store the typed cell pointer so enclosing-scope reads
                                    // know what type to load from the cell.
                                    namedValues_[name] = cellPtrTyped;
                            boxedVarTypes_[name] = cellTy;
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
                        std::map<std::string, llvm::Value*> savedCapturedVals;
                        for (const auto& name : freeVarNames) {
                            auto nit = namedValues_.find(name);
                            if (nit != namedValues_.end())
                                savedCapturedVals[name] = nit->second;
                        }
                        llvm::Value* closurePtr = emitClosure(fname, rhsExpr, freeVarNames, freeVarValues);
                        closureCaptureCount_[fname] = numCaptured;
                        closureUserParamCount_[fname] = static_cast<uint32_t>(paramNames.size());
                        for (const auto& kv : savedCapturedVals)
                            namedValues_[kv.first] = kv.second;
                        builder_.CreateStore(closurePtr, allocaInst);
                    } else {
                        llvm::Function* tmplFn = emitTemplateMetaFunc(fname, rhsExpr);
                        if (tmplFn) {
                            templateFunctions_[fname] = tmplFn;
                            namedValues_[varName] = tmplFn;
                            builder_.CreateStore(tmplFn, allocaInst);
                        }
                    }
                } else {
                    llvm::Value* initVal = lowerExpr(node->children[2]);
                    if (initVal) {
                        llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
                        llvm::AllocaInst* alloca2 = createEntryBlockAlloca(fn2, varName, initVal->getType());
                        builder_.CreateStore(initVal, alloca2);
                        namedValues_[varName] = alloca2;
                    }
                }
            }
        }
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

    if (first && first->kind == "RETURN") {
        llvm::Value* retVal = builder_.getInt64(0);
        if (node->children.size() >= 2) {
            llvm::Value* v = lowerExpr(node->children[1]);
            if (v) retVal = v;
        }
        builder_.CreateRet(retVal);
        return;
    }

    if (node->children.size() >= 2 && node->children[1] && node->children[1]->kind == "CHAR(63)") {
        llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();

        llvm::Value* condVal = lowerExpr(node->children[0]);
        if (!condVal) return;

        llvm::Value* cond;
        if (condVal->getType()->isIntegerTy(1)) {
            cond = condVal;
        } else {
            cond = builder_.CreateICmpNE(condVal, builder_.getInt64(0), "if_cond");
        }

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

        llvm::BasicBlock* thenBB = llvm::BasicBlock::Create(context_, "if.then", fn2);
        llvm::BasicBlock* endBB = llvm::BasicBlock::Create(context_, "if.end", fn2);
        llvm::BasicBlock* elseBB = hasElse ? llvm::BasicBlock::Create(context_, "if.else", fn2) : nullptr;

        builder_.CreateCondBr(cond, thenBB, elseBB ? elseBB : endBB);

        builder_.SetInsertPoint(thenBB);
        lowerStmt(thenScope);
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateBr(endBB);
        }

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
        auto savedNamed = namedValues_;
        // Handle both unwrap_stmt_list (new: IDENTIFIER:expr) and expr_list (legacy: just expr)
        AstPtr unwrapList = findChild(node, "unwrap_stmt_list");
        AstPtr exprList = findChild(node, "expr_list");
        if (unwrapList) {
            for (const auto& us : unwrapList->children) {
                if (!us || us->kind != "unwrap_stmt") continue;
                // unwrap_stmt: IDENTIFIER ':' expr
                if (us->children.size() < 3) continue;
                AstPtr idNode = us->children[0];
                AstPtr exprNode = us->children[2];
                if (!idNode || idNode->kind != "IDENTIFIER" || !exprNode || exprNode->kind != "expr") continue;

                std::string varName = idNode->text;

                llvm::Value* ptrVal = lowerExpr(exprNode);
                if (!ptrVal) continue;

                llvm::Value* ptr = builder_.CreateIntToPtr(ptrVal, builder_.getPtrTy(), "unwrap_ptr");
                llvm::Value* loaded = builder_.CreateLoad(builder_.getInt64Ty(), ptr, "unwrap_val");

                llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
                llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn2, varName, builder_.getInt64Ty());
                builder_.CreateStore(loaded, allocaInst);
                namedValues_[varName] = allocaInst;
            }
        } else if (exprList) {
            // Legacy: * (expr_list) { scope }
            for (const auto& e : exprList->children) {
                if (!e || e->kind != "expr") continue;
                llvm::Value* ptrVal = lowerExpr(e);
                if (!ptrVal) continue;

                std::string varName;
                if (e->children.size() == 1 && e->children[0] && e->children[0]->kind == "IDENTIFIER") {
                    varName = e->children[0]->text;
                }

                if (!varName.empty()) {
                    llvm::Value* ptr = builder_.CreateIntToPtr(ptrVal, builder_.getPtrTy(), "unwrap_ptr");
                    llvm::Value* loaded = builder_.CreateLoad(builder_.getInt64Ty(), ptr, "unwrap_val");

                    llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
                    llvm::AllocaInst* allocaInst = createEntryBlockAlloca(fn2, varName, builder_.getInt64Ty());
                    builder_.CreateStore(loaded, allocaInst);
                    namedValues_[varName] = allocaInst;
                }
            }
        }

        for (const auto& c : node->children) {
            if (c && c->kind == "scope") lowerStmt(c);
        }

        namedValues_ = std::move(savedNamed);
        return;
    }

    if (first && first->kind == "CHAR(63)" && node->children.size() >= 2 && node->children[1] && node->children[1]->kind == "CHAR(40)") {
        // ? (cast_stmt_list) { then_scope } [ : { else_scope } ]
        // Cast/else: try each cast_stmt, execute then_scope on success, else_scope on failure.
        AstPtr castList = findChild(node, "cast_stmt_list");
        AstPtr thenScope = nullptr;
        AstPtr elseScope = nullptr;
        for (size_t i = 2; i < node->children.size(); ++i) {
            if (node->children[i] && node->children[i]->kind == "scope") {
                if (!thenScope) thenScope = node->children[i];
                else { elseScope = node->children[i]; }
            }
        }
        if (!thenScope) return;

        llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
        llvm::BasicBlock* thenBB = llvm::BasicBlock::Create(context_, "cast.then", fn2);
        llvm::BasicBlock* elseBB = elseScope ? llvm::BasicBlock::Create(context_, "cast.else", fn2) : nullptr;
        llvm::BasicBlock* endBB = llvm::BasicBlock::Create(context_, "cast.end", fn2);

        // Collect all cast_stmt children
        std::vector<AstPtr> castStmts;
        if (castList) {
            for (const auto& c : castList->children) {
                if (c && c->kind == "cast_stmt") castStmts.push_back(c);
            }
        }

        // Emit all cast attempts sequentially; each sets a success flag and binds variables
        // on success. We use a single success flag alloca.
        llvm::AllocaInst* successFlag = createEntryBlockAlloca(fn2, "cast_success", builder_.getInt1Ty());
        builder_.CreateStore(builder_.getInt1(false), successFlag);

        // Save named values scope so we can restore bindings if cast fails
        auto savedNamed = namedValues_;

        for (size_t ci = 0; ci < castStmts.size(); ++ci) {
            AstPtr cs = castStmts[ci];
            if (!cs) continue;

            // Find binding name (IDENTIFIER at children[0])
            std::string bindName;
            if (cs->children.size() >= 1 && cs->children[0] && cs->children[0]->kind == "IDENTIFIER") {
                bindName = cs->children[0]->text;
            }

            // Find expr (value to cast) - children[2]
            AstPtr exprNode = nullptr;
            // Find type (target type) - children[4] for type cast, or '.' IDENTIFIER for member cast
            AstPtr typeNode = nullptr;
            bool isVariantMemberCast = false;
            std::string memberName;

            for (size_t i = 0; i < cs->children.size(); ++i) {
                if (cs->children[i] && cs->children[i]->kind == "expr") {
                    exprNode = cs->children[i];
                } else if (cs->children[i] && cs->children[i]->kind == "type") {
                    typeNode = cs->children[i];
                } else if (cs->children[i] && cs->children[i]->text == "." && i + 1 < cs->children.size() &&
                           cs->children[i + 1] && cs->children[i + 1]->kind == "IDENTIFIER") {
                    isVariantMemberCast = true;
                    memberName = cs->children[i + 1]->text;
                }
            }

            if (!exprNode) continue;

            llvm::Value* exprVal = lowerExpr(exprNode);
            if (!exprVal) continue;

            // Create a basic block for this cast attempt
            llvm::BasicBlock* attemptBB = llvm::BasicBlock::Create(context_, "cast.attempt", fn2);
            llvm::BasicBlock* nextAttemptBB = (ci + 1 < castStmts.size())
                ? llvm::BasicBlock::Create(context_, "cast.next", fn2) : nullptr;

            // Only attempt this cast if not already succeeded
            llvm::Value* alreadySuccess = builder_.CreateLoad(builder_.getInt1Ty(), successFlag, "already_success");
            builder_.CreateCondBr(alreadySuccess, thenBB, attemptBB);

            builder_.SetInsertPoint(attemptBB);

            bool castSucceeded = false;

            if (isVariantMemberCast) {
                // Variant member cast: x : v -> .MemberName
                // exprVal should be a variant { i32 tag, i8* payload }
                // Look up variant type info for the variable
                // Find the variant variable name from the expr
                std::string variantVarName;
                if (exprNode->children.size() == 1 && exprNode->children[0] && exprNode->children[0]->kind == "IDENTIFIER") {
                    variantVarName = exprNode->children[0]->text;
                }

                auto vviIt = variantVarTypes_.find(variantVarName);
                if (vviIt != variantVarTypes_.end()) {
                    const auto& vvi = vviIt->second;
                    // Find member index by name
                    uint32_t memberIdx = 0;
                    bool found = false;
                    for (size_t i = 0; i < vvi.memberNames.size(); ++i) {
                        if (vvi.memberNames[i] == memberName) {
                            memberIdx = static_cast<uint32_t>(i);
                            found = true;
                            break;
                        }
                    }
                    if (found) {
                        // Load the variant from the variable's alloca
                        auto nvIt = namedValues_.find(variantVarName);
                        if (nvIt != namedValues_.end()) {
                            llvm::Value* variantPtr = nvIt->second;
                            llvm::Value* tagVal = builder_.CreateLoad(builder_.getInt32Ty(), variantPtr, "variant_tag");
                            llvm::Value* expectedTag = builder_.getInt32(static_cast<int>(memberIdx));
                            llvm::Value* tagMatch = builder_.CreateICmpEQ(tagVal, expectedTag, "tag_match");

                            // If tag matches, load payload and bind
                            llvm::BasicBlock* matchBB = llvm::BasicBlock::Create(context_, "cast.match", fn2);
                            llvm::BasicBlock* noMatchBB = nextAttemptBB ? nextAttemptBB : elseBB;
                            if (!noMatchBB) noMatchBB = endBB;

                            builder_.CreateCondBr(tagMatch, matchBB, noMatchBB);

                            builder_.SetInsertPoint(matchBB);
                            llvm::Value* payloadPtr = builder_.CreateGEP(builder_.getInt32Ty(), variantPtr,
                                                                          builder_.getInt64(1), "variant_payload_gep");
                            llvm::Value* payload = builder_.CreateLoad(builder_.getInt8PtrTy(), payloadPtr, "variant_payload");

                            // Determine the payload type based on member type
                            if (memberIdx < vvi.memberLlvmTypes.size()) {
                                llvm::Type* payloadTy = vvi.memberLlvmTypes[memberIdx];
                                if (payloadTy->isDoubleTy()) {
                                    payload = builder_.CreateBitCast(payload, payloadTy->getPointerTo(), "payload_typed");
                                    payload = builder_.CreateLoad(builder_.getDoubleTy(), payload, "variant_val_dec");
                                } else if (payloadTy->isPointerTy()) {
                                    payload = builder_.CreateBitCast(payload, payloadTy->getPointerTo(), "payload_typed");
                                    payload = builder_.CreateLoad(builder_.getInt8PtrTy(), payload, "variant_val_ptr");
                                } else {
                                    payload = builder_.CreateBitCast(payload, builder_.getInt64Ty()->getPointerTo(), "payload_typed");
                                    payload = builder_.CreateLoad(builder_.getInt64Ty(), payload, "variant_val_int");
                                }
                            } else {
                                payload = builder_.CreateLoad(builder_.getInt64Ty(), builder_.CreateBitCast(payload, builder_.getInt64Ty()->getPointerTo(), "payload_typed"), "variant_val_int");
                            }

                            // Create alloca for the binding and store the value
                            llvm::AllocaInst* bindAlloca = createEntryBlockAlloca(fn2, bindName, payload->getType());
                            builder_.CreateStore(payload, bindAlloca);
                            namedValues_[bindName] = bindAlloca;

                            builder_.CreateStore(builder_.getInt1(true), successFlag);
                            builder_.CreateBr(thenBB);
                            castSucceeded = true;
                        }
                    }
                }
            } else if (typeNode) {
                // Simple type cast: x : expr -> Type
                // Just bind the expression value to the name (type compatibility
                // is checked at the semantic level).
                llvm::Type* castTy = llvmTypeForAst(typeNode);
                if (!castTy) castTy = exprVal->getType();

                // Convert exprVal to castTy if needed
                llvm::Value* finalVal = exprVal;
                if (castTy->isDoubleTy() && !exprVal->getType()->isDoubleTy()) {
                    finalVal = builder_.CreateSIToFP(exprVal, builder_.getDoubleTy(), "sitod");
                } else if (!castTy->isDoubleTy() && exprVal->getType()->isDoubleTy()) {
                    finalVal = builder_.CreateFPToSI(exprVal, builder_.getInt64Ty(), "dtosi");
                }

                llvm::AllocaInst* bindAlloca = createEntryBlockAlloca(fn2, bindName, finalVal->getType());
                builder_.CreateStore(finalVal, bindAlloca);
                namedValues_[bindName] = bindAlloca;

                builder_.CreateStore(builder_.getInt1(true), successFlag);
                builder_.CreateBr(thenBB);
                castSucceeded = true;
            }

            if (!castSucceeded) {
                // Cast failed, try next attempt or go to else/end
                if (nextAttemptBB) {
                    builder_.CreateBr(nextAttemptBB);
                } else if (elseBB) {
                    builder_.CreateBr(elseBB);
                } else {
                    builder_.CreateBr(endBB);
                }
            }

            builder_.SetInsertPoint(nextAttemptBB ? nextAttemptBB : (elseBB ? elseBB : endBB));
        }

        // Branch to then or else based on success flag
        builder_.SetInsertPoint(endBB); // move insert point to end for final branch
        // Actually we need to branch from the current position
        // The last attempt's fall-through goes to nextAttemptBB/elseBB/endBB
        // We need to ensure we end up at thenBB or elseBB/endBB

        // Emit then scope
        builder_.SetInsertPoint(thenBB);
        for (const auto& c : castStmts) {
            // Bindings are already in namedValues_ from successful cast
        }
        lowerStmt(thenScope);
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateBr(endBB);
        }

        // Emit else scope
        if (elseBB) {
            builder_.SetInsertPoint(elseBB);
            // Restore named values (remove bindings from failed casts)
            namedValues_ = savedNamed;
            lowerStmt(elseScope);
            if (!builder_.GetInsertBlock()->getTerminator()) {
                builder_.CreateBr(endBB);
            }
        }

        builder_.SetInsertPoint(endBB);
        namedValues_ = savedNamed;
        return;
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
                    if (auto* typeGv = module_->getGlobalVariable("__at_last_value_type")) {
                        builder_.CreateStore(v->getType()->isDoubleTy()
                            ? builder_.getInt8(2)
                            : builder_.getInt8(1), typeGv, "set_last_val_type");
                    }
                    if (v->getType()->isDoubleTy())
                        v = builder_.CreateBitCast(v, builder_.getInt64Ty(), "d2i");
                    builder_.CreateStore(v, gv);
                }
            }
        }
    }
    return;
}

} // namespace at
