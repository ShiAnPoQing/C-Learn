# Identifiers

## General

Syntax

```
identifier:
    identifier-nondigit
    identifier identifier-nondigit
    identifier digit

identifier-nondigit:
    nondigit
    universal-character-name 通用字符名称
    other implementation-defined characters 其他实现定义的字符

nondigit: one of
    _
    abcdefghijklmnopqrstuvwxyz
    ABCDEFGHIJKLMNOPQRSTUVWXYZ

digit: one of 0123456789
```

Semantics

2
标识符是一系列非数字字符（包括下划线 `_`、小写和大写拉丁字母以及其他字符）和数字，它指定一个或多个实体，如 6.2.1 中所述。
小写和大写字母是不同的。
标识符的最大长度没有具体限制。

3
标识符中的每个通用字符名称应指定一个字符，该字符在 ISO/IEC 10646 中的编码落入附件 D.59) 中规定的范围之一。
起始字符不应是指定数字的通用字符名称。
实现可能允许不属于基本源字符集的多字节字符出现在标识符中；
哪些字符及其与通用字符名称的对应关系是实现定义的。

4
当预处理标记在翻译阶段 7 期间转换为标记时，如果预处理标记可以转换为关键字或标识符，则将其转换为关键字。

Implementation limits 实施限制

5
如 5.2.4.1 中讨论的，实现可以限制标识符中有效初始字符的数量；
外部名称（具有外部链接的标识符）的限制可能比内部名称（宏名称或不具有外部链接的标识符）的限制更严格。
标识符中有效字符的数量是由实现定义的。

6
任何有效字符不同的标识符都是不同的标识符。
如果两个标识符仅在无意义字符上有所不同，则行为未定义。

Forward references: universal character names (6.4.3), macro replacement (6.10.3).

## Predefined identifiers 预定义标识符

Semantics

1
标识符`__func__`应由翻译器隐式声明，就好像紧跟在每个函数定义的左大括号之后，声明

```c
static const char __func__[] = "function-name";
```

出现，其中 `function-name` 是词法封闭函数的名称。

2
该名称的编码方式就好像隐式声明已写入源字符集中，然后转换为执行字符集，如转换阶段 5 所示。

3
EXAMPLE
考虑代码片段：

```c
#include <stdio.h>
void myfunc(void)
{
    printf("%s\n", __func__);
    /* ... */
}
```

每次调用该函数时，都会打印到标准输出流：

```bash
myfunc
```

Forward references: function definitions (6.9.1).
