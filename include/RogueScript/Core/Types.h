#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace RogueScript {

// 基础类型别名
using Int = int64_t;
using Float = double;
using Byte = uint8_t;

// 值类型枚举
enum class ValueType : uint8_t {
    Null,
    Bool,
    Number,
    String,
    Array,
    Table,
    Function,
    NativeFunc,
    Coroutine,
    UserData
};

// 前向声明
class Value;
class Object;
class String;
class Array;
class Table;
class Function;
class Coroutine;
class VM;

// 原生函数类型
using NativeFunction = std::function<Value(VM*, const std::vector<Value>&)>;

// 获取类型名称
inline const char* getTypeName(ValueType type) {
    switch (type) {
        case ValueType::Null:       return "null";
        case ValueType::Bool:       return "bool";
        case ValueType::Number:     return "number";
        case ValueType::String:     return "string";
        case ValueType::Array:      return "array";
        case ValueType::Table:      return "table";
        case ValueType::Function:   return "function";
        case ValueType::NativeFunc: return "native_function";
        case ValueType::Coroutine:  return "coroutine";
        case ValueType::UserData:   return "userdata";
        default:                    return "unknown";
    }
}

} // namespace RogueScript
