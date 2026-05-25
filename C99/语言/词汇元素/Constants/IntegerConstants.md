# Integer constants

Syntax

1

```
integer-constant:
    decimal-constant integer-suffix_opt
    octal-constant integer-suffix_opt
    hexadecimal-constant integer-suffix_opt

decimal-constant:
    nonzero-digit
    decimal-constant digit

octal-constant:
    0
    octal-constant octal-digit

hexadecimal-constant:
    hexadecimal-prefix hexadecimal-digit
    hexadecimal-constant hexadecimal-digit

hexadecimal-prefix: one of
    0x 0X

nonzero-digit: one of
    123456789

octal-digit: one of
    01234567

hexadecimal-digit: one of
    0123456789
    abcdef
    ABCDEF

integer-suffix:
    unsigned-suffix long-suffix_opt
    unsigned-suffix long-long-suffix
    long-suffix unsigned-suffix_opt
    long-long-suffix unsigned-suffix_opt

unsigned-suffix: one of
    uU

long-suffix: one of
    lL

long-long-suffix: one of
    ll LL
```

✓Description(废话)

2✓废话
整数常量以数字开头，但没有句点或指数部分。
它可能有一个指定其基数的前缀和一个指定其类型的后缀。

3✓废话
十进制常量以非零数字开头，由一系列十进制数字组成。
八进制常量由前缀`0`（可选）后跟数字`0`到`7`的序列组成。
十六进制常量由前缀`0x`或`0X`组成，后跟一系列十进制数字和字母`a`（或`A`）到`f`（或`F`），值分别为 `10` 到 `15`。

Semantics

4✓废话
十进制常数的值以 10 为基数计算；
八进制常数的值以 8 为基数计算；
十六进制常量的值，基数为 16。
词法上的第一个数字是最重要的。

5有用
整数常量的类型是可以表示其值的相应列表中的第一个。

如果整数常量不能用其列表中的任何类型表示，则它可能具有扩展整数类型（如果扩展整数类型可以表示其值）。
如果常量列表中的所有类型都有符号，则扩展整数类型也应有符号。
如果常量列表中的所有类型均为无符号，则扩展整数类型应为无符号。
如果列表同时包含有符号和无符号类型，则扩展整数类型可以是有符号或无符号的。
