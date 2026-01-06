#include "RogueScript/Core/Object.h"
#include <functional>

namespace RogueScript {

// StringObject 实现
StringObject::StringObject(const std::string& str)
    : Object(ObjectType::String), value(str) {
    hash = std::hash<std::string>{}(value);
}

StringObject::StringObject(std::string&& str)
    : Object(ObjectType::String), value(std::move(str)) {
    hash = std::hash<std::string>{}(value);
}

// ArrayObject 实现
Value ArrayObject::pop() {
    if (elements.empty()) {
        return Value();  // 返回null
    }
    Value val = elements.back();
    elements.pop_back();
    return val;
}

// TableObject 实现
Value TableObject::get(const std::string& key) const {
    auto it = fields.find(key);
    if (it != fields.end()) {
        return it->second;
    }
    return Value();  // 返回null
}

void TableObject::set(const std::string& key, Value val) {
    fields[key] = val;
}

bool TableObject::has(const std::string& key) const {
    return fields.find(key) != fields.end();
}

void TableObject::remove(const std::string& key) {
    fields.erase(key);
}

} // namespace RogueScript
