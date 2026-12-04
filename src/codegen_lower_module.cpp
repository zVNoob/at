#include "codegen_lower.h"

namespace at {

llvm::Type* CodeGenLower::llvmTypeForAst(const AstPtr& typeNode) {
    if (!typeNode) return builder_.getInt64Ty();
    if (typeNode->kind == "IDENTIFIER") {
        if (typeNode->text == "int" || typeNode->text == "`0`")
            return builder_.getInt64Ty();
        if (typeNode->text == "decimal" || typeNode->text == "`3.14`")
            return builder_.getDoubleTy();
        if (typeNode->text == "string" || typeNode->text == "`\"\"`")
            return builder_.getInt8PtrTy();
        return builder_.getInt64Ty();
    }
    return builder_.getInt64Ty();
}

llvm::Constant* CodeGenLower::getRttiForType(const AstPtr& typeNode) {
    if (!typeNode) return builder_.getInt64(0);
    return llvm::ConstantInt::get(builder_.getInt64Ty(), 0);
}

llvm::GlobalVariable* CodeGenLower::getOrCreateModuleDescriptor(const std::string& modName) {
    auto it = moduleDescriptorGlobals_.find(modName);
    if (it != moduleDescriptorGlobals_.end()) return it->second;

    std::vector<llvm::Type*> memberTys;
    for (int i = 0; i < 16; ++i) memberTys.push_back(builder_.getInt8PtrTy());
    llvm::StructType* descStructTy = llvm::StructType::create(context_, memberTys, modName + "_desc");

    llvm::Constant* nullPtr = llvm::ConstantPointerNull::get(builder_.getInt8PtrTy());
    std::vector<llvm::Constant*> members(memberTys.size(), nullPtr);
    auto* descInit = llvm::ConstantStruct::get(descStructTy, members);

    std::string gvName = "@ModuleDesc_" + modName;
    auto* gv = new llvm::GlobalVariable(*module_, descStructTy, true,
        llvm::GlobalValue::PrivateLinkage, descInit, gvName);
    gv->setSection("at.module_descs");
    gv->setAlignment(llvm::Align(8));

    moduleDescriptorGlobals_[modName] = gv;
    return gv;
}

llvm::GlobalVariable* CodeGenLower::emitModuleDescriptor(const std::string& modName,
                                                          const std::vector<std::string>& fnNames) {
    (void)fnNames;
    return getOrCreateModuleDescriptor(modName);
}

} // namespace at
