# RogueScript 开发进度

## 项目概述

RogueScript 是一个用 C++17 编写的轻量级脚本语言，采用树遍历解释器模式。

## 已完成模块

### 1. 词法分析 (Lexer)

- **文件**: `include/RogueScript/Compiler/Lexer.h`, `src/Compiler/Lexer.cpp`
- **功能**:
  - Token 识别
  - 关键字映射 (var, func, if, while, return 等)
  - 运算符识别 (算术、比较、逻辑)
  - 字符串和数字字面量
  - 注释处理 (单行 `//`, 多行 `/* */`)

### 2. 语法分析 (Parser)

- **文件**: `include/RogueScript/Compiler/Parser.h`, `src/Compiler/Parser.cpp`
- **功能**:
  - 递归下降解析
  - AST 构建
  - 运算符优先级处理
  - 支持的语法:
    - 变量声明 `var x = 10;`
    - 函数声明 `func foo() {}`
    - if/while/for 语句 (解析支持)
    - 表达式解析

### 3. AST 定义

- **文件**: `include/RogueScript/Compiler/AST.h`
- **表达式节点**: LiteralExpr, IdentifierExpr, UnaryExpr, BinaryExpr, AssignExpr, CallExpr, GetExpr, IndexExpr, ArrayExpr
- **语句节点**: ExprStmt, VarDeclStmt, BlockStmt, IfStmt, WhileStmt, ForStmt, ReturnStmt, FuncDeclStmt

### 4. 类型系统

- **文件**: `include/RogueScript/Core/Value.h`, `include/RogueScript/Core/Types.h`
- **功能**:
  - NaN-boxing 值表示
  - 支持类型: Null, Bool, Number, String, Array, Table, Function

### 5. 对象系统

- **文件**: `include/RogueScript/Core/Object.h`, `src/Core/Object.cpp`
- **功能**:
  - StringObject (字符串)
  - ArrayObject (数组)
  - TableObject (哈希表)
  - GC 标记支持

### 6. 解释器

- **文件**: `include/RogueScript/Runtime/Interpreter.h`, `src/Runtime/Interpreter.cpp`
- **当前支持**:
  - 变量声明和存储
  - 四则运算 (+ - * /)
  - 变量读取

## 当前能力

```javascript
var x = 1 + 2 * 3;  // 输出: var x = 7
```

## 待实现功能

### 高优先级

| 功能 | 说明 |
|------|------|
| 比较运算 | `> < >= <= == !=` |
| if/else | 条件分支执行 |
| while | 循环执行 |
| print | 输出功能 |
| 赋值语句 | `x = 10;` |

### 中优先级

| 功能 | 说明 |
|------|------|
| 函数 | 定义和调用 |
| 字符串 | 字符串类型和操作 |
| for 循环 | `for (init; cond; inc)` |

### 低优先级

| 功能 | 说明 |
|------|------|
| 数组 | `[1, 2, 3]` |
| 对象 | `{a: 1, b: 2}` |
| 类 | `class Foo {}` |
| 错误处理 | try/catch |
| 模块 | import/export |

## 目标示例

完成高优先级功能后，可运行:

```javascript
var i = 0;
while (i < 5) {
    print(i);
    i = i + 1;
}
```

## 编译命令

```bash
clang++ -std=c++17 -I include \
    src/Compiler/Lexer.cpp \
    src/Compiler/Parser.cpp \
    src/Core/Object.cpp \
    src/Runtime/Interpreter.cpp \
    tests/main.cpp \
    -o test.exe
```
