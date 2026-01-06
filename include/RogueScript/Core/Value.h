#pragma once

#include "Types.h"
#include <cstring>
#include <cassert>

namespace RogueScript {

/**
 * NaN-boxing 值类型
 *
 * IEEE 754 double的NaN有很多位可以用来存储其他类型的数据：
 * - 如果是NaN，指数位全为1，尾数位非零
 * - 我们使用quiet NaN（最高尾数位为1）
 * - 剩余51位可以存储类型标签和数据
 *
 * 布局：
 * - Number: 正常的double值
 * - 其他类型: NaN + 类型标签 + 数据
 */

// NaN-boxing 常量
constexpr uint64_t QNAN     = 0x7ffc000000000000;  // quiet NaN
constexpr uint64_t SIGN_BIT = 0x8000000000000000;
constexpr uint64_t TAG_MASK = 0x0003000000000000;  // 2位类型标签

// 类型标签（存储在NaN的尾数位中）
constexpr uint64_t TAG_NULL   = 0x0001000000000000;
constexpr uint64_t TAG_FALSE  = 0x0002000000000000;
constexpr uint64_t TAG_TRUE   = 0x0003000000000000;
constexpr uint64_t TAG_OBJECT = SIGN_BIT;  // 对象指针使用符号位

// 预定义的特殊值
constexpr uint64_t VAL_NULL  = QNAN | TAG_NULL;
constexpr uint64_t VAL_FALSE = QNAN | TAG_FALSE;
constexpr uint64_t VAL_TRUE  = QNAN | TAG_TRUE;

class Object;  // 前向声明

class Value {
public:
    // 构造函数
    Value() : m_bits(VAL_NULL) {}
    Value(std::nullptr_t) : m_bits(VAL_NULL) {}
    Value(bool b) : m_bits(b ? VAL_TRUE : VAL_FALSE) {}
    Value(double num);
    Value(int num) : Value(static_cast<double>(num)) {}
    Value(int64_t num) : Value(static_cast<double>(num)) {}
    Value(Object* obj);

    // 类型检查
    bool isNull() const { return m_bits == VAL_NULL; }
    bool isBool() const { return (m_bits | 1) == VAL_TRUE; }
    bool isNumber() const { return (m_bits & QNAN) != QNAN; }
    bool isObject() const { return (m_bits & (QNAN | SIGN_BIT)) == (QNAN | SIGN_BIT); }

    ValueType type() const;

    // 值获取
    bool asBool() const;
    double asNumber() const;
    Object* asObject() const;

    // 类型转换辅助
    template<typename T> T* as() const;

    // 运算符
    bool operator==(const Value& other) const;
    bool operator!=(const Value& other) const { return !(*this == other); }

    // 真值判断
    bool isTruthy() const;

    // 调试用
    std::string toString() const;

private:
    uint64_t m_bits;

    // 辅助函数
    static uint64_t doubleToUint64(double d) {
        uint64_t bits;
        std::memcpy(&bits, &d, sizeof(double));
        return bits;
    }

    static double uint64ToDouble(uint64_t bits) {
        double d;
        std::memcpy(&d, &bits, sizeof(double));
        return d;
    }
};

// 内联实现
inline Value::Value(double num) {
    m_bits = doubleToUint64(num);
}

inline Value::Value(Object* obj) {
    m_bits = QNAN | SIGN_BIT | reinterpret_cast<uint64_t>(obj);
}

inline ValueType Value::type() const {
    if (isNumber()) return ValueType::Number;
    if (isNull()) return ValueType::Null;
    if (isBool()) return ValueType::Bool;
    if (isObject()) {
        // 根据Object类型返回具体类型
        return ValueType::String;  // TODO: 根据实际对象类型返回
    }
    return ValueType::Null;
}

inline bool Value::asBool() const {
    assert(isBool());
    return m_bits == VAL_TRUE;
}

inline double Value::asNumber() const {
    assert(isNumber());
    return uint64ToDouble(m_bits);
}

inline Object* Value::asObject() const {
    assert(isObject());
    return reinterpret_cast<Object*>(m_bits & ~(QNAN | SIGN_BIT));
}

inline bool Value::isTruthy() const {
    if (isNull()) return false;
    if (isBool()) return asBool();
    return true;  // 数字和对象都是真值
}

inline bool Value::operator==(const Value& other) const {
    if (isNumber() && other.isNumber()) {
        return asNumber() == other.asNumber();
    }
    return m_bits == other.m_bits;
}

} // namespace RogueScript
