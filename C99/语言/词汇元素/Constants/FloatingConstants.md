# Floating constants

Syntax

1

```
floating-constant:
    decimal-floating-constant
    hexadecimal-floating-constant

decimal-floating-constant:
    fractional-constant exponent-part_opt floating-suffix_opt
    digit-sequence exponent-part floating-suffix_opt

hexadecimal-floating-constant:
    hexadecimal-prefix hexadecimal-fractional-constant
    binary-exponent-part floating-suffix_opt
    hexadecimal-prefix hexadecimal-digit-sequence
    binary-exponent-part floating-suffix_opt

fractional-constant:
    digit-sequence_opt . digit-sequence
    digit-sequence .

exponent-part:
    e sign_opt digit-sequence
    E sign_opt digit-sequence

sign: one of
    +-

digit-sequence:
    digit
    digit-sequence digit

hexadecimal-fractional-constant:
    hexadecimal-digit-sequence_opt . hexadecimal-digit-sequence
    hexadecimal-digit-sequence .

binary-exponent-part:
    p sign_opt digit-sequence
    P sign_opt digit-sequence

hexadecimal-digit-sequence:
    hexadecimal-digit
    hexadecimal-digit-sequence hexadecimal-digit

floating-suffix: one of
    flFL
```

```
digit-sequence? . digit-sequence exponent-part?  floating-suffix?
digit-sequence .                 exponent-part?  floating-suffix?

                              e+1?
11.11                         E+1？              f?
.11          x                e-1?       x       l? 
11.                           E-1?               F?
                              e1?                L?
                              E1? 

digit-sequence                   exponent-part   floating-suffix?

            e+1
            E+1        f?
            e-1        l?
11     x    E-1    x   F?
            e1         L?
            E1 
```

Description

2
浮点常量有一个尾数部分，后面可以跟一个指数部分和一个指定其类型的后缀。
有效数部分的组成部分可以包括表示整数部分的数字序列、后跟句点(.)、后跟表示小数部分的数字序列。
指数部分的组成部分是 e、E、p 或 P，后跟由可选的带符号数字序列组成的指数。
必须存在整数部分或小数部分；对于十进制浮点常量，必须存在周期或指数部分。

Semantics

3
有效数部分被解释为（十进制或十六进制）有理数；
指数部分的数字序列被解释为十进制整数。
对于十进制浮点常量，指数表示有效数部分要缩放的 10 次方。
对于十六进制浮点常量，指数表示有效数部分要缩放的 2 的幂。
对于十进制浮点常量，以及当 FLT_RADIX 不是 2 的幂时的十六进制浮点常量，结果要么是最接近的可表示值，要么是紧邻最接近可表示值的较大或较小的可表示值，以实现定义的方式选择。
对于十六进制浮点常量，当 FLT_RADIX 是 2 的幂时，结果会正确舍入。

4

无后缀浮点常量的类型为 `double`。
如果后缀为字母 f 或 F，则其类型为 `float`。
如果后缀为字母 l 或 L，则其类型为 `long double`。

5

浮点常量会像在翻译时一样转换为内部格式。
浮点常量的转换不应在执行时引发异常条件或浮点异常。

Recommended practice 推荐做法

6
如果十六进制常量无法以其计算格式准确表示，则实现应生成诊断消息；然后实施应继续进行程序的翻译。

7
浮点常量的翻译时转换应与库函数（例如 `strtod`）对字符串的执行时转换相匹配，给出适合两种转换的匹配输入、相同的结果格式和默认执行时舍入。
