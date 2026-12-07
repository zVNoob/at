#pragma once

#include <memory>
#include <string>
#include <vector>

namespace at {

struct AstNode;
using AstPtr = std::shared_ptr<AstNode>;

struct Type;
using TypePtr = std::shared_ptr<Type>;

struct Type {
    virtual ~Type() = default;
    std::string name;
    int templateParams = 0;
};

struct PrimitiveType : Type {
    enum class Kind { Int, Decimal, String, Bool, Void, Unknown };
    Kind kind = Kind::Unknown;
};

struct PointerType : Type {
    TypePtr pointee;
};

struct ReferenceType : Type {
    TypePtr referent;
    bool isMutable = false;
};

struct ArrayType : Type {
    TypePtr element;
};

struct FunctionType : Type {
    std::vector<TypePtr> params;
    std::vector<std::string> paramNames;
    TypePtr returnType;
    std::vector<std::string> templateParamNames;
    // Body scope node for constraint checking.
    void* body = nullptr;
};

struct ClassType : Type {
    // Filled in by semantic analyzer.
    void* scope = nullptr;
};

struct AliasType : Type {
    TypePtr target;
};

struct ClosureType : Type {
    // Types of captured variables (all i64 for now)
    std::vector<TypePtr> capturedTypes;
    // Names of captured variables (for codegen to know what to capture)
    std::vector<std::string> capturedNames;
    // The underlying function type: (closure_ptr, user_params...) -> return
    TypePtr fnType;
};

struct FutureType : Type {
    // The type of value contained in the future
    TypePtr element;
};

struct VariantType : Type {
    // Member types in declaration order; tag index = position in this list
    std::vector<TypePtr> members;
    // Member names (for cast to .MemberName)
    std::vector<std::string> memberNames;
    // True if member is a unit member (no payload)
    std::vector<bool> memberIsUnit;
};

TypePtr makePrimitive(PrimitiveType::Kind kind, const std::string& name);
TypePtr makePointer(TypePtr pointee);
TypePtr makeReference(TypePtr referent, bool isMutable);
TypePtr makeArray(TypePtr element);
TypePtr makeFunction(std::vector<TypePtr> params, TypePtr returnType);
TypePtr makeVariant(std::vector<TypePtr> members,
                    std::vector<std::string> memberNames,
                    std::vector<bool> memberIsUnit);
TypePtr makeFuture(TypePtr element);
TypePtr coroReturnType(TypePtr inner);

bool typesCompatible(const TypePtr& a, const TypePtr& b);

} // namespace at
