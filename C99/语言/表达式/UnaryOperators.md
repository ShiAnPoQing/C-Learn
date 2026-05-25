# Unary operators 一元运算符

Syntax

1

```
unary-expression:
    postfix-expression
    ++ unary-expression
    -- unary-expression
    unary-operator cast-expression
    sizeof unary-expression
    sizeof ( type-name )
unary-operator: one of
    & * + - ˜ !
```

## Prefix increment and decrement operators 前缀自增和自减运算符

Constraints

1
前缀递增或递减运算符的操作数应具有限定或不限定的实数或指针类型，并且应是可修改的左值。

Semantics

2
前缀 `++` 运算符的操作数的值递增。
结果是操作数自增后的新值。
表达式 `++E` 等价于 `(E+=1)`。
有关约束、类型、副作用、转换以及操作对指针的影响的信息，
请参阅加法运算符和复合赋值的讨论。

3
前缀 `--` 运算符类似于前缀 `++` 运算符，只不过操作数的值递减。

Forward references: additive operators (6.5.6), compound assignment (6.5.16.2).

## Address and indirection operators 地址和间接运算符

Constraints

1
一元 `&` 运算符的操作数应为函数指示符、`[]` 或一元 `*` 运算符的结果，
或者指定非位字段且未使用`register`存储类说明符声明的对象的左值。

2
一元 `*` 运算符的操作数应为指针类型。

Semantics

3
一元 `&` 运算符返回其操作数的地址。
如果操作数的类型为“type”，则结果的类型为“指向类型的指针”。
如果操作数是一元 `*` 运算符的结果，则该运算符和 `&` 运算符都不会被计算，
并且结果就像两者都被省略一样，除了对运算符的约束仍然适用并且结果不是左值之外。
同样，如果操作数是 `[]` 运算符的结果，则 `&` 运算符和 `[]` 隐含的一元 `*` 都不会被求值，
结果就像删除 `&` 运算符并将 `[]` 运算符更改为 `+` 运算符一样。

否则，结果是指向由其操作数指定的对象或函数的指针。

4
一元 `*` 运算符表示间接。
如果操作数指向函数，则结果是函数指示符；
如果它指向一个对象，则结果是指定该对象的左值。

如果操作数的类型为“指向类型的指针”，则结果的类型为“type”。
如果为指针分配了无效值，则一元 `*` 运算符的行为是未定义的。

Forward references: storage-class specifiers (6.7.1), structure and union specifiers (6.7.2.1).

## Unary arithmetic operators 一元算术运算符

Constraints

1
一元 `+` 或 `-` 运算符的操作数应具有算术类型；
`~` 运算符的操作数应具有整数类型；
`!` 运算符的操作数应具有标量类型。

Semantics

2
一元 + 运算符的结果是其（提升的）操作数的值。
对操作数执行整数提升，结果具有提升后的类型。

3
一元 - 运算符的结果是其（提升的）操作数的负数。
对操作数执行整数提升，结果具有提升后的类型。

4
`~` 运算符的结果是其（提升的）操作数的按位求补（即，当且仅当转换后的操作数中的相应位未设置时，结果中的每个位才被设置）。
对操作数执行整数提升，结果具有提升后的类型。
如果提升的类型是无符号类型，则表达式 `~E` 相当于该类型可表示的最大值减去 `E`。

5
逻辑非运算符的结果！如果其操作数的值比较不等于 0，则为 0；如果其操作数的值比较等于 0，则为 1。结果的类型为 int。表达式 !E 等价于 (0==E)。

## The `sizeof` operators

Constraints

1

`sizeof` 运算符不得应用于具有函数类型或不完整类型的表达式、此类类型的括号名称或指定位字段成员的表达式。

Semantics

2
`sizeof` 运算符生成其操作数的大小（以字节为单位），该操作数可以是表达式或带括号的类型名称。
大小由操作数的类型决定。
结果是一个整数。
如果操作数的类型是变长数组类型，则对操作数求值；
否则，不计算操作数并且结果是整型常量。

3
当应用于具有 `char`、`unsigned char` 或`signed char` 类型（或其限定版本）的操作数时，结果为 1。
当应用于具有数组类型的操作数时，结果是数组中的总字节数。
当应用于具有结构体或联合类型的操作数时，结果是此类对象中的总字节数，包括内部填充和尾部填充

4
结果的值是实现定义的，其类型（无符号整数类型）是 `size_t`，在 `<stddef.h>` （和其他标头）中定义。

5
EXAMPLE 1
`sizeof` 运算符的主要用途是与存储分配器和 I/O 系统等例程进行通信。
存储分配函数可能接受要分配的对象的大小（以字节为单位）并返回指向 void 的指针。例如：

```c
extern void *alloc(size_t);
double *dp = alloc(sizeof *dp);
```

6
EXAMPLE 2
`sizeof` 运算符的另一个用途是计算数组中的元素数量：

```c
sizeof array / sizeof array[0]
```

7
EXAMPLE 3
在此示例中，计算并从函数返回可变长度数组的大小：

```c
#include <stddef.h>
size_t fsize3(int n)
{
    char b[n+3]; // variable length array
    return sizeof b; // execution time sizeof
}
int main()
{
    size_t size;
    size = fsize3(10); // fsize3 returns 13
    return 0;
}
```

Forward references: common definitions \<stddef.h> (7.17), declarations (6.7), structure and union specifiers (6.7.2.1), type names (6.7.6), array declarators (6.7.5.2).
