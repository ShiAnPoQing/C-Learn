# Character constants

Syntax

1

```
character-constant:
    ' c-char-sequence '
    L' c-char-sequence '

c-char-sequence:
    c-char
    c-char-sequence c-char

c-char:
    any member of the source character set except the single-quote ', backslash \, or new-line character
    源字符集的任何成员，除了单引号 '、反斜杠 \ 或换行符
    escape-sequence

escape-sequence:
    simple-escape-sequence
    octal-escape-sequence
    hexadecimal-escape-sequence
    universal-character-name

simple-escape-sequence: one of
    \' \" \? \\
    \a \b \f \n \r \t \v

octal-escape-sequence:
    \ octal-digit
    \ octal-digit octal-digit
    \ octal-digit octal-digit octal-digit

hexadecimal-escape-sequence:
    \x hexadecimal-digit
    hexadecimal-escape-sequence hexadecimal-digit
```

```c
'A'
L'A'

'ABCD'
L'ABCD'

'\''
'\"'
'\?'
'\\'
'\a'
'\b'
'\f'
'\n'
'\r'
'\t'
'\v'

// 八进制转义队列：整数 -> 字符

'\7'
'\77'
'\777'

// 十六进制转义队列：整数 -> 字符

'\xF'
'\xFF'
```

Description

2
整型字符常量是用单引号括起来的一个或多个多字节字符的序列，如“x”。
宽字符常量是相同的，只是以字母 L 为前缀。
除了稍后详细介绍的一些例外情况外，序列的元素是源字符集的任何成员；
它们以实现定义的方式映射到执行字符集的成员

3

单引号 `'`、双引号 `"`、问号 `?`、反斜杠 `\` 和任意整数值可根据下表的转义序列表示：

```
single quote '          \'
double quote "          \"
question mark ?         \?
backslash \             \\
octal character         \octal digits
hexadecimal character   \x hexadecimal digits
```

4
双引号 `"` 和问号 `?` 可以分别由其本身或转义序列 `\"` 和 `\?` 表示，但单引号 `'` 和反斜杠 `\` 应分别由转义序列 `\'` 和 `\\` 表示。

5
八进制转义序列中反斜杠后面的八进制数字被视为整数字符常量的单个字符或宽字符常量的单个宽字符的构造的一部分。
如此形成的八进制整数的数值指定所需字符或宽字符的值。

6
十六进制转义序列中反斜杠和字母 `x` 后面的十六进制数字被视为整数字符常量的单个字符或宽字符常量的单个宽字符的构造的一部分。
如此形成的十六进制整数的数值指定所需字符或宽字符的值。

7
每个八进制或十六进制转义序列是可以构成转义序列的最长字符序列。

8
此外，不在基本字符集中的字符可以用通用字符名称表示，某些非图形字符可以用由反斜杠 `\` 后跟小写字母组成的转义序列表示：`\a`、`\b`、`\f`、`\n`、`\r`、`\t` 和 `\v`。

Constraints 约束条件

9
八进制或十六进制转义序列的值应在整数字符常量的 `unsigned char` 类型或与宽字符常量的 `wchar_t` 对应的无符号类型的可表示值范围内。

Semantics

10

整型字符常量的类型为 `int`。
包含映射到单字节执行字符的单个字符的整型字符常量的值是解释为整数的映射字符表示形式的数值。
包含多个字符（例如“ab”）或包含不映射到单字节执行字符的字符或转义序列的整型字符常量的值是实现定义的。
如果整型字符常量包含单个字符或转义序列，则其值是当值为单个字符或转义序列的值的 `char` 类型对象转换为 `int` 类型时得到的值。

11
宽字符常量的类型为 `wchar_t`，它是 `<stddef.h>` 标头中定义的整数类型。
包含映射到扩展执行字符集成员的单个多字节字符的宽字符常量的值是与该多字节字符对应的宽字符，
如 `mbtowc` 函数所定义，具有实现定义的当前语言环境。
包含多个多字节字符或包含未在扩展执行字符集中表示的多字节字符或转义序列的宽字符常量的值是实现定义的。

12
示例 1 构造 `\0` 通常用于表示空字符。

13
示例 2 考虑对整数使用补码表示，对 `char` 类型的对象使用八位的实现。
在 `char` 类型与有符号 `char` 具有相同值范围的实现中，整型字符常量 `\xFF` 的值为 -1；
如果 `char` 类型与 `unsigned char` 具有相同的值范围，则字符常量 `\xFF` 的值为 +255。

14
示例 3 即使 `char` 类型的对象使用 8 位，构造 `\x123` 也指定仅包含一个字符的整型字符常量，因为十六进制转义序列仅由非十六进制字符终止。
要指定包含值为`\x12`和“3”的两个字符的整型字符常量，可以使用结构`\0223`，因为八进制转义序列在三个八进制数字之后终止。
（这个两字符整型字符常量的值是实现定义的。）

15
示例 4 即使 `wchar_t` 类型的对象使用 12 位或更多位，构造 `L'\1234'` 也指定由值 `0123` 和 '4' 组合产生的实现定义值

Forward references: common definitions \<stddef.h> (7.17), the mbtowc function (7.20.7.2).
