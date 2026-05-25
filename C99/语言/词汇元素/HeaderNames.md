# Header names

Syntax

1

```
header-name:
    < h-char-sequence >
    " q-char-sequence "

h-char-sequence:
    h-char
    h-char-sequence h-char

h-char:
    any member of the source character set except the new-line character and >

q-char-sequence:
    q-char
    q-char-sequence q-char

q-char:
    any member of the source character set except the new-line character and "
```

Semantics

2
两种形式的头名称的序列都以实现定义的方式映射到头或外部源文件名，如 6.10.2 中指定的

3
如果字符 `'`、`\`、`"`、`//` 或 `/*` 出现在 `<` 和 `>` 分隔符之间的序列中，则行为未定义。
类似地，如果字符 `'`、`\`、`//` 或 `/*` 出现在 `"` 分隔符之间的序列中，则行为未定义。68)
标头名称预处理标记仅在 `#include` 预处理指令内被识别。

4
示例 以下字符序列：

```c
0x3<1/a.h>1e2
#include <1/a.h>
#define const.member@$
```

形成以下预处理标记序列（每个单独的预处理标记由左侧的 { 和右侧的 } 分隔）。

```
{0x3}{<}{1}{/}{a}{.}{h}{>}{1e2}
{#}{include}{<1/a.h>}
{#}{define}{const}{.}{member}{@}{$}
```

Forward references: source file inclusion (6.10.2).
