#pragma once

#include "Types.h"
#include "Value.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace RogueScript {

// 对象类型枚举
enum class ObjectType : uint8_t {
    String,
    Array,
    Table,
    Function,
    NativeFunc,
    Coroutine,
    UserData
};

// 所有堆分配对象的基类
class Object {
public:
    ObjectType objType;
    bool isMarked = false;  // GC标记
    Object* next = nullptr; // GC链表

    virtual ~Object() = default;

    // 类型检查
    bool isString() const { return objType == ObjectType::String; }
    bool isArray() const { return objType == ObjectType::Array; }
    bool isTable() const { return objType == ObjectType::Table; }
    bool isFunction() const { return objType == ObjectType::Function; }

protected:
    Object(ObjectType type) : objType(type) {}
};

// 字符串对象
class StringObject : public Object {
public:
    std::string value;
    size_t hash;

    StringObject(const std::string& str);
    StringObject(std::string&& str);

    bool operator==(const StringObject& other) const {
        return hash == other.hash && value == other.value;
    }
};

// 数组对象
class ArrayObject : public Object {
public:
    std::vector<Value> elements;

    ArrayObject() : Object(ObjectType::Array) {}
    ArrayObject(std::initializer_list<Value> init)
        : Object(ObjectType::Array), elements(init) {}

    size_t size() const { return elements.size(); }
    Value& operator[](size_t index) { return elements[index]; }
    const Value& operator[](size_t index) const { return elements[index]; }

    void push(Value val) { elements.push_back(val); }
    Value pop();
};

// 表/字典对象
class TableObject : public Object {
public:
    std::unordered_map<std::string, Value> fields;

    TableObject() : Object(ObjectType::Table) {}

    Value get(const std::string& key) const;
    void set(const std::string& key, Value val);
    bool has(const std::string& key) const;
    void remove(const std::string& key);
};

} // namespace RogueScript
