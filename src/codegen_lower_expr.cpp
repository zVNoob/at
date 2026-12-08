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
#include <cstdlib>
#include <cerrno>
#include <cstring>

#include "../std_modules/at_sigs.h"

namespace at {

//------------------------------------------------------------------------------
// Numeric literal parsing
//
// The lexer preserves the raw token text including radix prefixes
// (0x/0X hex, 0b/0B binary, 0o/0O octal) and underscore separators (1_000).
// This helper validates and parses the literal according to the language's
// numeric syntax, reporting errors instead of silently producing zero.
//------------------------------------------------------------------------------

// Remove underscore separators from a digit string after validating placement.
// `base` is the numeric radix (2, 8, 10, or 16) used to validate digit chars.
// Returns true on success, false if underscores are misplaced (leading,
// trailing, adjacent, or after a radix prefix) or if a non-underscore char
// is not a valid digit for the base.
static bool stripUnderscores(const std::string& src, int base, std::string& out) {
    out.clear();
    out.reserve(src.size());
    bool prevDigit = false;
    for (size_t i = 0; i < src.size(); ++i) {
        char c = src[i];
        if (c == '_') {
            // Underscore must be between two valid digits
            if (!prevDigit || i + 1 >= src.size())
                return false;
            char next = src[i + 1];
            bool valid = false;
            if (base == 16) valid = std::isxdigit(static_cast<unsigned char>(next));
            else if (base == 10) valid = std::isdigit(static_cast<unsigned char>(next));
            else if (base == 8) valid = (next >= '0' && next <= '7');
            else if (base == 2) valid = (next == '0' || next == '1');
            if (!valid) return false;
            prevDigit = false;
        } else {
            out.push_back(c);
            bool validDigit = false;
            if (base == 16) validDigit = std::isxdigit(static_cast<unsigned char>(c));
            else if (base == 10) validDigit = std::isdigit(static_cast<unsigned char>(c));
            else if (base == 8) validDigit = (c >= '0' && c <= '7');
            else if (base == 2) validDigit = (c == '0' || c == '1');
            prevDigit = validDigit;
        }
    }
    // Must not end with underscore
    return !out.empty() && out.back() != '_';
}

// Parse an integer literal token. Handles decimal, 0x/0X hex, 0b/0B binary,
// 0o/0O octal, and underscore separators. Returns false on parse failure.
static bool parseIntegerLiteral(const std::string& text, long long& value) {
    // Determine base from prefix before stripping underscores
    int base = 10;
    size_t prefixLen = 0;
    if (text.size() >= 2 && text[0] == '0') {
        char c = text[1];
        if (c == 'x' || c == 'X') { base = 16; prefixLen = 2; }
        else if (c == 'b' || c == 'B') { base = 2; prefixLen = 2; }
        else if (c == 'o' || c == 'O') { base = 8; prefixLen = 2; }
    }

    std::string digits;
    if (!stripUnderscores(text, base, digits)) return false;

    // Remove the radix prefix from digits
    std::string numPart = digits.substr(prefixLen);

    // Validate all remaining chars are valid for the base
    for (size_t i = 0; i < numPart.size(); ++i) {
        char c = numPart[i];
        bool valid = false;
        if (base == 16) valid = std::isxdigit(static_cast<unsigned char>(c));
        else if (base == 10) valid = std::isdigit(static_cast<unsigned char>(c));
        else if (base == 8) valid = (c >= '0' && c <= '7');
        else if (base == 2) valid = (c == '0' || c == '1');
        if (!valid) return false;
    }

    errno = 0;
    char* end = nullptr;
    long long v = std::strtoll(numPart.c_str(), &end, base);
    if (errno != 0 || end == numPart.c_str() || *end != '\0') return false;
    value = v;
    return true;
}

// Parse a decimal literal token. Handles decimal point, exponent notation,
// and underscore separators. Returns false on parse failure.
static bool parseDecimalLiteral(const std::string& text, double& value) {
    // Decimal uses base 10 for underscore validation
    std::string digits;
    if (!stripUnderscores(text, 10, digits)) return false;

    // Validate characters: digits, '.', 'e', 'E', '+', '-'
    bool hasDot = false, hasExp = false;
    for (size_t i = 0; i < digits.size(); ++i) {
        char c = digits[i];
        if (c == '.') {
            if (hasDot || hasExp) return false;
            hasDot = true;
        } else if (c == 'e' || c == 'E') {
            if (hasExp) return false;
            hasExp = true;
        } else if (c == '+' || c == '-') {
            // Sign only allowed at start or right after exponent
            if (i != 0 && digits[i - 1] != 'e' && digits[i - 1] != 'E')
                return false;
        } else if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    if (digits.empty() || digits == "." || digits == "+" || digits == "-")
        return false;

    errno = 0;
    char* end = nullptr;
    double v = std::strtod(digits.c_str(), &end);
    if (errno != 0 || end == digits.c_str() || *end != '\0') return false;
    value = v;
    return true;
}

llvm::Value* CodeGenLower::lowerExpr(const AstPtr& node) {
    if (!node) return nullptr;
    if (node->kind == "expr" && node->children.size() == 1) {
        return lowerExpr(node->children[0]);
    }
    if (node->kind == "INTEGER") {
        long long value;
        if (parseIntegerLiteral(node->text, value))
            return builder_.getInt64(value);
        if (sem_) sem_->error(node, "invalid integer literal: '" + node->text + "'");
        return builder_.getInt64(0);
    }
    if (node->kind == "DECIMAL") {
        double value;
        if (parseDecimalLiteral(node->text, value))
            return llvm::ConstantFP::get(builder_.getContext(), llvm::APFloat(value));
        if (sem_) sem_->error(node, "invalid decimal literal: '" + node->text + "'");
        return llvm::ConstantFP::get(builder_.getContext(), llvm::APFloat(0.0));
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
            llvm::GlobalValue::PrivateLinkage, strArray, strName);
        strGV->setSection("at.strings");
        strGV->setAlignment(llvm::Align(1));
        llvm::Value* strPtr = builder_.CreateBitCast(strGV, builder_.getInt8PtrTy(), "str");
        return strPtr;
    }
    if (node->kind == "TRUE" || node->kind == "FALSE") {
        return builder_.getInt64(node->kind == "TRUE" ? 1 : 0);
    }
    if (node->kind == "IDENTIFIER") {
        if (auto* mod = module_->getNamedGlobal(node->text)) {
            llvm::Value* descPtr = builder_.CreateBitCast(mod, builder_.getInt8PtrTy(), "importdesc");
            return descPtr;
        }
        auto it = namedValues_.find(node->text);
        if (it != namedValues_.end()) {
            llvm::Value* val = it->second;
            if (auto* allocaInst = llvm::dyn_cast<llvm::AllocaInst>(val)) {
                // Boxed captured cell: namedValues_[name] is an alloca holding
                // the cell pointer (ptr). Load the cell pointer, then load the
                // value from the cell using boxedVarTypes_ for the element type.
                auto bit = boxedVarTypes_.find(node->text);
                if (bit != boxedVarTypes_.end()) {
                    llvm::Type* cellTy = bit->second;
                    llvm::Value* cellPtr = builder_.CreateLoad(builder_.getPtrTy(), val, node->text + "_cell");
                    if (cellTy->isDoubleTy())
                        return builder_.CreateLoad(builder_.getDoubleTy(), cellPtr, node->text);
                    if (cellTy->isPointerTy())
                        return builder_.CreateLoad(builder_.getInt8PtrTy(), cellPtr, node->text);
                    return builder_.CreateLoad(builder_.getInt64Ty(), cellPtr, node->text);
                }
                // Normal stack alloca - load based on alloca's allocated type
                llvm::Type* allocaTy = allocaInst->getAllocatedType();
                if (allocaTy->isDoubleTy())
                    return builder_.CreateLoad(builder_.getDoubleTy(), val, node->text);
                if (allocaTy->isPointerTy())
                    return builder_.CreateLoad(builder_.getInt8PtrTy(), val, node->text);
                return builder_.CreateLoad(builder_.getInt64Ty(), val, node->text);
            }
            // Boxed heap cell: val is the cell pointer (i8*) directly (used
            // inside closure inner function where namedValues_ was set before
            // the cell-slot alloca replaced it). Look up cell's element type
            // from boxedVarTypes_ to load correctly.
            auto bit = boxedVarTypes_.find(node->text);
            if (bit != boxedVarTypes_.end()) {
                llvm::Type* cellTy = bit->second;
                if (cellTy->isDoubleTy())
                    return builder_.CreateLoad(builder_.getDoubleTy(), val, node->text);
                if (cellTy->isPointerTy())
                    return builder_.CreateLoad(builder_.getInt8PtrTy(), val, node->text);
                return builder_.CreateLoad(builder_.getInt64Ty(), val, node->text);
            }
            // Fallback: load as i64.
            return builder_.CreateLoad(builder_.getInt64Ty(), val, node->text);
        }
        return builder_.getInt64(0);
    }
    if (node->kind == "ADDR_OF") {
        if (node->children.size() < 2) return nullptr;
        AstPtr operand = node->children[1];

        if (operand && operand->kind == "IDENTIFIER") {
            auto it = namedValues_.find(operand->text);
            if (it != namedValues_.end()) {
                return builder_.CreateBitCast(it->second, builder_.getInt8PtrTy(), "addr");
            }
        }

        llvm::Value* val = lowerExpr(operand);
        if (!val) return nullptr;
        llvm::AllocaInst* allocaInst = builder_.CreateAlloca(val->getType(), nullptr, "addr_of_tmp");
        builder_.CreateStore(val, allocaInst);
        llvm::Value* addr = builder_.CreateBitCast(allocaInst, builder_.getInt8PtrTy(), "addr");
        return addr;
    }
    if (node->kind == "expr" && node->children.size() >= 2) {
        if (node->children[0] && node->children[0]->text == "-" &&
            node->children.size() == 2) {
            llvm::Value* v = lowerExpr(node->children[1]);
            if (!v) return nullptr;
            if (v->getType()->isDoubleTy())
                return builder_.CreateFNeg(v, "fneg");
            return builder_.CreateNeg(v, "neg");
        }

        if (node->children.size() == 3 && node->children[1]) {
            std::string op = node->children[1]->text;
            if (op == "+" || op == "-" || op == "*" || op == "/" || op == "%" ||
                op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">=") {
                llvm::Value* l = lowerExpr(node->children[0]);
                llvm::Value* r = lowerExpr(node->children[2]);
                if (!l || !r) return nullptr;

                bool useFP = l->getType()->isDoubleTy() || r->getType()->isDoubleTy();

                if (useFP) {
                    if (!l->getType()->isDoubleTy())
                        l = builder_.CreateSIToFP(l, builder_.getDoubleTy(), "sitod");
                    if (!r->getType()->isDoubleTy())
                        r = builder_.CreateSIToFP(r, builder_.getDoubleTy(), "sitod");
                }

                if (op == "+") return useFP ? builder_.CreateFAdd(l, r, "fadd") : builder_.CreateAdd(l, r, "add");
                if (op == "-") return useFP ? builder_.CreateFSub(l, r, "fsub") : builder_.CreateSub(l, r, "sub");
                if (op == "*") return useFP ? builder_.CreateFMul(l, r, "fmul") : builder_.CreateMul(l, r, "mul");
                if (op == "/") return useFP ? builder_.CreateFDiv(l, r, "fdiv") : builder_.CreateSDiv(l, r, "div");
                if (op == "%") return useFP ? builder_.CreateFRem(l, r, "frem") : builder_.CreateSRem(l, r, "rem");
                if (op == "==") return useFP ? builder_.CreateFCmpOEQ(l, r, "feq") : builder_.CreateICmpEQ(l, r, "eq");
                if (op == "!=") return useFP ? builder_.CreateFCmpONE(l, r, "fne") : builder_.CreateICmpNE(l, r, "ne");
                if (op == "<")  return useFP ? builder_.CreateFCmpOLT(l, r, "flt") : builder_.CreateICmpSLT(l, r, "lt");
                if (op == "<=") return useFP ? builder_.CreateFCmpOLE(l, r, "fle") : builder_.CreateICmpSLE(l, r, "le");
                if (op == ">")  return useFP ? builder_.CreateFCmpOGT(l, r, "fgt") : builder_.CreateICmpSGT(l, r, "gt");
                if (op == ">=") return useFP ? builder_.CreateFCmpOGE(l, r, "fge") : builder_.CreateICmpSGE(l, r, "ge");
                return builder_.getInt64(0);
            }
        }
    }

    // Ternary expression: cond ? true_expr : false_expr (5 children)
    if (node->kind == "expr" && node->children.size() == 5 &&
        node->children[1] && node->children[1]->kind == "CHAR(63)" &&
        node->children[3] && node->children[3]->kind == "CHAR(58)") {
        llvm::Value* condVal = lowerExpr(node->children[0]);
        if (!condVal) return nullptr;

        // Convert condition to i1 if needed
        if (!condVal->getType()->isIntegerTy(1)) {
            condVal = builder_.CreateICmpNE(condVal, builder_.getInt64(0), "ternary.cond");
        }

        llvm::Function* fn2 = builder_.GetInsertBlock()->getParent();
        llvm::BasicBlock* trueBB = llvm::BasicBlock::Create(context_, "ternary.true", fn2);
        llvm::BasicBlock* falseBB = llvm::BasicBlock::Create(context_, "ternary.false", fn2);
        llvm::BasicBlock* mergeBB = llvm::BasicBlock::Create(context_, "ternary.merge", fn2);

        builder_.CreateCondBr(condVal, trueBB, falseBB);

        // True branch
        builder_.SetInsertPoint(trueBB);
        llvm::Value* trueVal = lowerExpr(node->children[2]);
        if (!trueVal) return nullptr;
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateBr(mergeBB);
        }
        llvm::BasicBlock* trueEndBB = builder_.GetInsertBlock();

        // False branch
        builder_.SetInsertPoint(falseBB);
        llvm::Value* falseVal = lowerExpr(node->children[4]);
        if (!falseVal) return nullptr;
        if (!builder_.GetInsertBlock()->getTerminator()) {
            builder_.CreateBr(mergeBB);
        }
        llvm::BasicBlock* falseEndBB = builder_.GetInsertBlock();

        // Merge with PHI node
        builder_.SetInsertPoint(mergeBB);
        // Determine common type: promote int to decimal if needed
        llvm::Type* phiTy = trueVal->getType();
        if (trueVal->getType()->isIntegerTy() && falseVal->getType()->isDoubleTy()) {
            phiTy = falseVal->getType();
            trueVal = builder_.CreateSIToFP(trueVal, builder_.getDoubleTy(), "sitod");
        } else if (trueVal->getType()->isDoubleTy() && falseVal->getType()->isIntegerTy()) {
            phiTy = trueVal->getType();
            falseVal = builder_.CreateSIToFP(falseVal, builder_.getDoubleTy(), "sitod");
        }
        llvm::PHINode* phi = builder_.CreatePHI(phiTy, 2, "ternary.result");
        phi->addIncoming(trueVal, trueEndBB);
        phi->addIncoming(falseVal, falseEndBB);
        return phi;
    }
    {
        bool hasCall = false;
        for (const auto& c : node->children) if (c && c->text == "(") { hasCall = true; break; }
        if (hasCall) {
            AstPtr calleeNode = node->children.empty() ? nullptr : node->children[0];
            std::string calleeName;
            if (calleeNode && calleeNode->kind == "IDENTIFIER") {
                calleeName = calleeNode->text;
            } else if (calleeNode && calleeNode->kind == "expr" && !calleeNode->children.empty()) {
                AstPtr walk = calleeNode;
                while (walk && walk->kind == "expr" && !walk->children.empty()) walk = walk->children[0];
                if (walk && walk->kind == "IDENTIFIER") calleeName = walk->text;
            }

            std::vector<llvm::Value*> args;
            for (const auto& c : node->children) {
                if (c && c->kind == "expr_list") {
                    for (const auto& a : c->children) {
                        if (a && a->kind == "expr") {
                            llvm::Value* v = lowerExpr(a);
                            if (v) args.push_back(v);
                        }
                    }
                } else if (c && c->kind == "expr" && c != calleeNode) {
                    llvm::Value* v = lowerExpr(c);
                    if (v) args.push_back(v);
                }
            }

            if (!calleeName.empty()) {
                if (auto* fn = module_->getFunction(calleeName)) {
                    return builder_.CreateCall(fn, args, "call");
                }
                if (auto it = namedValues_.find(calleeName); it != namedValues_.end()) {
                    if (auto* fn = llvm::dyn_cast<llvm::Function>(it->second)) {
                        return builder_.CreateCall(fn, args, "call");
                    }
                }
                auto ccIt = closureCaptureCount_.find(calleeName);
                if (ccIt != closureCaptureCount_.end() && ccIt->second > 0) {
                    auto nvIt = namedValues_.find(calleeName);
                    if (nvIt != namedValues_.end()) {
                        llvm::Value* closurePtrVal = builder_.CreateLoad(builder_.getInt64Ty(), nvIt->second, calleeName + "_closure");
                        llvm::Value* closurePtr = builder_.CreateIntToPtr(closurePtrVal, builder_.getPtrTy(), "closure_ptr_val");
                        llvm::Value* fnPtrSlot = builder_.CreateGEP(builder_.getInt64Ty(), closurePtr, builder_.getInt64(0), "closure_fn_slot");
                        llvm::Value* fnPtr = builder_.CreateLoad(builder_.getInt64Ty(), fnPtrSlot, "closure_fn_ptr");
                        std::vector<llvm::Type*> callArgTys;
                        callArgTys.push_back(builder_.getInt64Ty());
                        for (auto& a : args) callArgTys.push_back(a->getType());
                        llvm::FunctionType* callFnTy = llvm::FunctionType::get(builder_.getInt64Ty(), callArgTys, false);
                        // fnPtr is PtrToInt(innerFn) stored as i64; convert back to function pointer for indirect call
                        llvm::Value* fnPtrPtr = builder_.CreateIntToPtr(fnPtr, builder_.getPtrTy(), "closure_fn_ptr_ptr");
                        llvm::Value* fnPtrCast = builder_.CreateBitCast(fnPtrPtr, callFnTy->getPointerTo(), "closure_fn_ptr_cast");
                        std::vector<llvm::Value*> callArgs;
                        callArgs.push_back(closurePtrVal);
                        for (auto& a : args) callArgs.push_back(a);
                        return builder_.CreateCall(callFnTy, fnPtrCast, callArgs, "closure_call");
                    }
                }
                {
                    std::vector<llvm::Type*> argTys;
                    for (auto& a : args) argTys.push_back(a->getType());
                    // Look up the return type from imported module signatures first.
                    // Falls back to i64 for unknown external functions.
                    llvm::Type* retTy = builder_.getInt64Ty();
                    auto rit = importedFunctionReturnTypes_.find(calleeName);
                    if (rit != importedFunctionReturnTypes_.end()) {
                        retTy = llvmTypeForBinSigType(rit->second);
                    } else {
                        // Heuristic: if all args are double, assume decimal return type.
                        bool allDouble = true;
                        for (auto& a : args) {
                            if (a->getType() != builder_.getDoubleTy()) {
                                allDouble = false;
                                break;
                            }
                        }
                        if (allDouble && !args.empty()) {
                            retTy = builder_.getDoubleTy();
                        }
                    }
                    llvm::FunctionType* fnTy = llvm::FunctionType::get(retTy, argTys, false);
                    llvm::Function* extFn = llvm::Function::Create(fnTy, llvm::Function::ExternalLinkage, calleeName, module_.get());
                    return builder_.CreateCall(extFn, args, "extcall");
                }
            }
            return builder_.getInt64(0);
        }
    }
    if (node->kind == "NEW") {
        if (node->children.empty()) return builder_.getInt64(0);
        std::string className = node->children[0]->text;
        std::vector<llvm::Value*> args;
        for (size_t i = 1; i < node->children.size(); ++i) {
            llvm::Value* arg = lowerExpr(node->children[i]);
            if (arg) args.push_back(arg);
        }
        if (functions_.count(className)) {
            return builder_.CreateCall(functions_[className], args, "newobj");
        }
        if (auto* fn = module_->getFunction(className)) {
            return builder_.CreateCall(fn, args, "newobj");
        }
        return builder_.getInt64(0);
    }
    if (node->kind == "DOT") {
        if (node->children.size() < 2) return builder_.getInt64(0);
        llvm::Value* obj = lowerExpr(node->children[0]);
        if (!obj) return builder_.getInt64(0);
        std::string field = node->children[1]->text;
        (void)field;
        return builder_.getInt64(0);
    }
    if (node->kind == "IF") {
        if (node->children.size() < 3) return builder_.getInt64(0);
        llvm::Value* cond = lowerExpr(node->children[0]);
        if (!cond) return builder_.getInt64(0);
        llvm::Value* thenV = lowerExpr(node->children[1]);
        llvm::Value* elseV = lowerExpr(node->children[2]);
        if (!thenV || !elseV) return builder_.getInt64(0);
        return builder_.getInt64(0);
    }
    if (node->kind == "BLOCK") {
        for (const auto& c : node->children) {
            if (c && c->kind == "expr") {
                llvm::Value* v = lowerExpr(c);
                if (v) return v;
            }
        }
        return nullptr;
    }
    return nullptr;
}

} // namespace at
