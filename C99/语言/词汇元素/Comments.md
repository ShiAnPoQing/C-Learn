# Comments

1

除了在字符常量、字符串文字或注释中之外，字符 `/*` 引入注释。
检查此类注释的内容只是为了识别多字节字符并查找终止它的字符 `*/`

2
除了在字符常量、字符串文字或注释中之外，字符 `//` 引入注释，其中包括直到但不包括下一个换行符的所有多字节字符。
检查此类注释的内容只是为了识别多字节字符并查找终止换行符。

3
EXAMPLE

```c
"a//b" // four-character string literal
#include "//e" // undefined behavior
// */ // comment, not syntax error
f = g/**//h; // equivalent to f = g / h;
//\
i(); // part of a two-line comment
/\
/ j(); // part of a two-line comment
#define glue(x,y) x##y
glue(/,/) k(); // syntax error, not comment
/*//*/ l(); // equivalent to l();
m = n//**/o
+ p; // equivalent to m = n + p;
```
