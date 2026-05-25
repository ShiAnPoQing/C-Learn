# Universal character names 通用字符名称

Syntax
1

```
universal-character-name:
    \u hex-quad
    \U hex-quad hex-quad

hex-quad:
    hexadecimal-digit hexadecimal-digit
    hexadecimal-digit hexadecimal-digit
```

Constraints 约束条件

2

通用字符名称不得指定除 `0024 ($)`、`0040 (@)` 或 `0060 (‘)` 之外的短标识符小于 `00A0` 的字符，也不得指定 `D800` 至 `DFFF`（含）范围内的字符。

Description

3
通用字符名称可以用在标识符、字符常量和字符串文字中来指定不在基本字符集中的字符。

Semantics
4
通用字符名称 `\Unnnnnnnnn` 指定八位短标识符（由 ISO/IEC 10646 指定）为 `nnnnnnnn` 的字符。
类似地，通用字符名 `\unnnn` 表示四位短标识符为 `nnnn`（八位短标识符为 `0000nnnn`）的字符。
