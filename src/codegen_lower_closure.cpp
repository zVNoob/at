#include "codegen_lower.h"

namespace at {

llvm::Value* CodeGenLower::emitClosure(const std::string& fname, const AstPtr& funcExpr,
                                        const std::vector<std::string>& capturedNames,
                                        const std::vector<llvm::Value*>& capturedValues) {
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

    std::vector<llvm::Type*> innerParamTys;
    innerParamTys.push_back(builder_.getInt64Ty());
    innerParamTys.insert(innerParamTys.end(), paramTys.begin(), paramTys.end());

    std::string innerName = fname + "_closure_inner";
    llvm::FunctionType* innerFT = llvm::FunctionType::get(builder_.getInt64Ty(), innerParamTys, false);
    llvm::Function* innerFn = llvm::Function::Create(innerFT, llvm::Function::ExternalLinkage, innerName, module_.get());
    llvm::BasicBlock* innerBB = llvm::BasicBlock::Create(context_, "entry", innerFn);
    builder_.SetInsertPoint(innerBB);
    currentFunction_ = innerFn;

    std::map<std::string, llvm::Value*> savedParamVals;
    for (const auto& pn : paramNames) {
        auto nit = namedValues_.find(pn);
        if (nit != namedValues_.end())
            savedParamVals[pn] = nit->second;
    }

    unsigned innerArgIdx = 0;
    for (auto& arg : innerFn->args()) {
        std::string argName = (innerArgIdx == 0) ? "closure_ptr" : paramNames[innerArgIdx - 1];
        arg.setName(argName);
        llvm::AllocaInst* allocaInst = createEntryBlockAlloca(innerFn, argName, arg.getType());
        builder_.CreateStore(&arg, allocaInst);
        namedValues_[argName] = allocaInst;
        ++innerArgIdx;
    }

    for (size_t i = 0; i < capturedNames.size(); ++i) {
        llvm::Value* closurePtrArg = &*innerFn->arg_begin();
        // closurePtrArg is i64 (PtrToInt of the closure_ptr). Use IntToPtr,
        // not BitCast, to convert i64 back to a pointer.
        llvm::Value* closurePtrCast = builder_.CreateIntToPtr(closurePtrArg, builder_.getPtrTy(), "closure_ptr_cast");
        llvm::Value* fieldPtr = builder_.CreateGEP(builder_.getInt64Ty(), closurePtrCast,
                                                   builder_.getInt64((int64_t)(i + 1)), "cap_field_" + capturedNames[i]);
        llvm::Value* addr_val = builder_.CreateLoad(builder_.getInt64Ty(), fieldPtr, capturedNames[i] + "_addr");

        // Determine the cell's LLVM type (set during capture in enclosing scope).
        auto bit = boxedVarTypes_.find(capturedNames[i]);
        llvm::Type* cellTy = (bit != boxedVarTypes_.end()) ? bit->second : builder_.getInt64Ty();

        // Convert cell address to typed pointer. Store the pointer directly in
        // namedValues_ so that IDENTIFIER reads dereference via boxedVarTypes_
        // (load the actual value from the cell, not the cell address).
        llvm::Value* cellPtr = builder_.CreateIntToPtr(addr_val, cellTy->getPointerTo(), capturedNames[i] + "_cell_ptr");
        namedValues_[capturedNames[i]] = cellPtr;
        boxedVarTypes_[capturedNames[i]] = cellTy;
        capturedVarOffsets_[capturedNames[i]] = i + 1;
    }

    AstPtr bodyNode = findChild(funcExpr, "scope");
    if (bodyNode) {
        lowerStmt(bodyNode);
    }

    if (!builder_.GetInsertBlock()->getTerminator()) {
        builder_.CreateRet(builder_.getInt64(0));
    }
    currentFunction_ = nullptr;

    // Keep captured variables in namedValues_ as cell pointers so that
    // subsequent assignments in the enclosing scope update the shared cell
    // (capture-by-reference semantics). Only erase temporary cleanup names.
    namedValues_.erase("closure_ptr");

    for (const auto& kv : savedParamVals)
        namedValues_[kv.first] = kv.second;
    for (const auto& pn : paramNames) {
        if (savedParamVals.find(pn) == savedParamVals.end())
            namedValues_.erase(pn);
    }

    for (const auto& name : capturedNames) {
        capturedVarOffsets_.erase(name);
    }

    if (savedBB) builder_.SetInsertPoint(savedBB);

    uint32_t numCaptured = static_cast<uint32_t>(capturedValues.size());
    llvm::Value* size = builder_.getInt64((numCaptured + 1) * 8);

    llvm::Function* mallocFn = module_->getFunction("at_malloc");
    if (!mallocFn) {
        llvm::FunctionType* mallocType = llvm::FunctionType::get(builder_.getPtrTy(), {builder_.getInt64Ty()}, false);
        mallocFn = llvm::Function::Create(mallocType, llvm::Function::ExternalLinkage, "at_malloc", module_.get());
    }
    llvm::Value* rawPtr = builder_.CreateCall(mallocFn, {size}, "closure_ptr_raw");
    llvm::Value* closurePtr = builder_.CreateBitCast(rawPtr, builder_.getInt8PtrTy(), "closure_ptr");

    llvm::Value* fnPtrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(0), "closure_fn_slot");
    builder_.CreateStore(builder_.CreatePtrToInt(innerFn, builder_.getInt64Ty()), fnPtrSlot);

    for (uint32_t i = 0; i < numCaptured; ++i) {
        llvm::Value* capSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr,
                                                   builder_.getInt64((int64_t)(i + 1)), "closure_cap_" + std::to_string(i));
        builder_.CreateStore(capturedValues[i], capSlot);
    }

    return builder_.CreatePtrToInt(closurePtr, builder_.getInt64Ty(), "closure_int");
}

} // namespace at
