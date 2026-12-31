#pragma once

#include <memory>
#include <variant>
#include <vector>

struct SwimType;
using TypeRef = std::shared_ptr<const SwimType>;

enum class PrimitiveKind {
    Int,
    Float,
    Double,
    Bool
};

struct PrimitiveType {
    PrimitiveKind kind;
};

struct ArrayType {
    TypeRef elementType;
};

struct FunctionType {
    std::vector<TypeRef> parameterTypes;
    TypeRef returnType;
};

struct SwimType {
    std::variant<PrimitiveType, ArrayType, FunctionType> typeDescription;
};
