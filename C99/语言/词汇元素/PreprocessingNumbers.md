# Preprocessing numbers

Syntax

1

```
pp-number:
    digit
    . digit
    pp-number digit
    pp-number identifier-nondigit
    pp-number e sign
    pp-number E sign
    pp-number p sign
    pp-number P sign
    pp-number .
```

Description

2
预处理编号以数字开头（可选地前面带有句点 (.)），后面可以是有效标识符字符和字符序列 `e+`、`e-`、`E+`、`E-`、`p+`、`p-`、`P+` 或 `P-`。

3
预处理数字标记在词法上包括所有浮点和整数常量标记。

Semantics

4
预处理数字没有类型或值；它在成功转换（作为转换阶段 7 的一部分）到浮点常量标记或整数常量标记后获取两者。
