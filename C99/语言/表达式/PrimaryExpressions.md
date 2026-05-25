# Primary expressions

Syntax

1

```
primary-expression:
    identifier
    constant
    string-literal
    ( expression )
```

Semantics

2
标识符是主要表达式，前提是它已被声明为指定对象（在这种情况下它是左值）或函数（在这种情况下它是函数指示符）。

3✓
常量是基本表达式。其类型取决于其形式和值

4
字符串文字是基本表达式。它是一个左值

5
带括号的表达式是主要表达式。
它的类型和值与不带括号的表达式的类型和值相同。
如果未加括号的表达式分别是左值、函数指示符或 `void` 表达式，则它是左值、函数指示符或 `void` 表达式

Forward references: declarations (6.7).
