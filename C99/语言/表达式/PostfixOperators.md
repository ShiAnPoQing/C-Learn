# Postfix operators

Syntax

1

```
postfix-expression:
    primary-expression
    postfix-expression [ expression ]
    postfix-expression ( argument-expression-list_opt )
    postfix-expression . identifier
    postfix-expression -> identifier
    postfix-expression ++
    postfix-expression --
    ( type-name ){ initializer-list }
    ( type-name ){ initializer-list ,}

argument-expression-list:
    assignment-expression
    argument-expression-list , assignment-expression
```

## 数组下标

Constraints 约束条件

1
其中一个表达式的类型应为“指向对象类型的指针”，另一个表达式应为整数类型，结果的类型为“type”。

Semantics

2
后缀表达式后跟方括号 `[]` 中的表达式是数组对象元素的下标指定。
下标运算符`[]`的定义是`E1[E2]`与`(*((E1)+(E2)))`相同。
由于适用于二元 `+` 运算符的转换规则，如果 `E1` 是数组对象（相当于指向数组对象的初始元素的指针）并且 `E2` 是整数，则 `E1[E2]` 指定 `E1` 的第 `E2` 个元素（从零开始计数）。

3
连续的下标运算符指定多维数组对象的元素。
如果 `E` 是维度为 `i × j × ... × k` 的 `n` 维数组 (`n ≥ 2`)，则 `E`（用作左值以外的用途）将转换为指向维度为 `j × ... × k` 的 `(n − 1)` 维数组的指针。
如果一元 `*` 运算符显式应用于该指针，或者由于下标而隐式应用于该指针，则结果是指向的 `(n − 1)` 维数组，
如果用作左值以外的其他数组，则该数组本身会转换为指针。
由此可见，数组按行优先顺序存储（最后一个下标变化最快）。

4
示例 考虑由声明定义的数组对象

```c
int x[3][5];
```

这里 `x` 是一个 `3 × 5` 的整数数组；
更准确地说，`x` 是一个由三个元素对象组成的数组，每个元素对象都是一个由五个 `int` 组成的数组。
在表达式 `x[i]` 中，相当于 `(*((x)+(i)))`，`x` 首先被转换为指向五个 `int` 的初始数组的指针。
然后根据 `x` 的类型调整`i`，从概念上讲，这需要将 `i` 乘以指针所指向的对象的大小，即五个 `int` 对象的数组。
将结果相加并应用间接寻址以生成五个整数的数组。
当在表达式 `x[i][j]` 中使用时，该数组依次转换为指向第一个 `int` 的指针，因此 `x[i][j]` 生成一个 `int`。

Forward references: additive operators (6.5.6), address and indirection operators (6.5.3.2), array declarators (6.7.5.2).

## Function calls

Constraints

1
表示被调用函数的表达式应具有指向返回 `void` 或返回除数组类型之外的对象类型的函数的类型指针。

2
如果表示被调用函数的表达式具有包含原型的类型，则参数的数量应与参数的数量一致。
每个参数应具有一个类型，以便可以将其值分配给具有其相应参数类型的非限定版本的对象。

Semantics

3
后缀表达式后跟括号 `()`，其中包含可能为空、以逗号分隔的表达式列表，这是函数调用。
后缀表达式表示被调用的函数。
表达式列表指定函数的参数。

4
参数可以是任何对象类型的表达式。
在准备调用函数时，将对参数进行求值，并为每个参数分配相应参数的值。

5
如果表示被调用函数的表达式具有指向返回对象类型的函数的类型指针，则函数调用表达式具有与该对象类型相同的类型，并且具有按 6.8.6.4 中指定的方式确定的值。
否则，函数调用的类型为 `void`。
如果尝试修改函数调用的结果或在下一个序列点之后访问它，则行为未定义。

6
如果表示被调用函数的表达式具有不包含原型的类型，则对每个参数执行整数提升，并且具有 `float` 类型的参数将提升为 `double`。
这些称为默认参数促销。
如果参数的数量不等于参数的数量，则行为未定义。
如果函数是使用包含原型的类型定义的，并且原型以省略号 `(, ...)` 结尾，或者提升后的参数类型与参数类型不兼容，则行为未定义。
如果函数定义的类型不包含原型，并且提升后的实参类型与提升后的参数类型不兼容，则行为未定义，
但以下情况除外：

- 一种提升类型是有符号整数类型，另一种提升类型是相应的无符号整数类型，并且该值可以用两种类型表示；
- 两种类型都是指向字符类型或 `void` 的限定或非限定版本的指针。

7
如果表示被调用函数的表达式具有包含原型的类型，则参数会像通过赋值一样隐式转换为相应参数的类型，并将每个参数的类型视为其声明类型的非限定版本。
函数原型声明符中的省略号表示法会导致参数类型转换在最后一个声明的参数之后停止。
默认参数提升是对尾随参数执行的。

8
没有隐式执行其他转换；特别是，参数的数量和类型不会与不包含函数原型声明符的函数定义中的参数进行比较

9
如果函数定义的类型与表示被调用函数的表达式所指向的（表达式的）类型不兼容，则行为未定义。

10
函数指示符、实际参数和实际参数中的子表达式的求值顺序未指定，但在实际调用之前有一个序列点。

11
应允许直接或通过任何其他函数链间接进行递归函数调用。

12 EXAMPLE In the function call

```
(*pf[f1()]) (f2(), f3() + f4())
```

函数 f1、f2、f3 和 f4 可以按任何顺序调用。
所有副作用都必须在调用 `pf[f1()]` 指向的函数之前完成。

Forward references: function declarators (including prototypes) (6.7.5.3), function definitions (6.9.1), the return statement (6.8.6.4), simple assignment (6.5.16.1)

## Structure and union members

Constraints

1
`.`运算符的第一个操作数应具有限定或不限定的结构或联合类型，第二个操作数应命名该类型的成员。

2
`->` 运算符的第一个操作数应具有类型“指向限定或非限定结构的指针”或“指向限定或非限定联合的指针”，第二个操作数应命名所指向类型的成员。

Semantics

3
后缀表达式后跟 `.` 运算符和标识符指定结构或联合对象的成员。
该值是指定成员的值，如果第一个表达式是左值，则该值是左值。
如果第一个表达式具有限定类型，则结果具有指定成员类型的限定版本。

4
后缀表达式后跟 `->` 运算符和标识符指定结构或联合对象的成员。
该值是第一个表达式所指向的对象的命名成员的值，并且是左值。
如果第一个表达式是指向限定类型的指针，则结果具有指定成员类型的限定版本。

5
为了简化联合的使用，做出了一个特殊的保证：
如果联合包含多个共享公共初始序列的结构（见下文），并且如果联合对象当前包含这些结构之一，
则允许在联合的完整类型声明可见的任何地方检查其中任何结构的公共初始部分。
如果对应的成员对于一个或多个初始成员的序列具有兼容的类型（并且，对于位字段，具有相同的宽度），则两个结构共享公共的初始序列。

6
示例 1 如果 `f` 是返回结构或联合的函数，并且 `x` 是该结构或联合的成员，则 `f().x` 是有效的后缀表达式，但不是左值。

7
EXAMPLE 2 In:

```c
struct s { int i; const int ci; };
struct s s;
const struct s cs;
volatile struct s vs;
```

各种成员都有类型

```
s.i int
s.ci const int
cs.i const int
cs.ci const int
vs.i volatile int
vs.ci volatile const int
```

8
示例 3 以下是有效片段：

```c
union {
    struct {
        int alltypes;
    } n;
    struct {
        int type;
        int intnode;
    } ni;
    struct {
        int type;
        double doublenode;
    } nf;
} u;
u.nf.type = 1;
u.nf.doublenode = 3.14;
/* ... */
if (u.n.alltypes == 1)
if (sin(u.nf.doublenode) == 0.0)
/* ... */
```

以下不是有效的片段（因为联合类型在函数 f 中不可见）：

```c
struct t1 { int m; };
struct t2 { int m; };
int f(struct t1 * p1, struct t2 * p2)
{
    if (p1->m < 0)
        p2->m = -p2->m;
    return p1->m;
}
int g()
{
    union {
        struct t1 s1;
        struct t2 s2;
    } u;
    /* ... */
    return f(&u.s1, &u.s2);
}
```

Forward references: address and indirection operators (6.5.3.2), structure and union specifiers (6.7.2.1).

## Postfix increment and decrement operators 后缀自增和自减运算符

Constraints

1
后缀递增或递减运算符的操作数应具有限定或不限定的实数或指针类型，并且应是可修改的左值。

Semantics

2
后缀++运算符的结果是操作数的值。
得到结果后，操作数的值递增。
（即，将适当类型的值 1 添加到其中。）
有关约束、类型和转换以及操作对指针的影响的信息，请参阅加法运算符和复合赋值的讨论。
更新操作数存储值的副作用应发生在前一个和下一个序列点之间

3
后缀 `--` 运算符类似于后缀 ++ 运算符，只不过操作数的值递减（即从中减去相应类型的值 1）。

Forward references: additive operators (6.5.6), compound assignment (6.5.16.2).

## Compound literals 复合字面量

Constraints

1
类型名称应指定对象类型或未知大小的数组，但不能指定变长数组类型。

2
任何初始值设定项都不得尝试为未包含在由复合文字指定的整个未命名对象中的对象提供值

3
如果复合文字出现在函数体之外，则初始值设定项列表应由常量表达式组成

Semantics

4
由带括号的类型名称和大括号括起来的初始值设定项列表组成的后缀表达式是复合文字。
它提供了一个未命名的对象，其值由初始化列表给出。

5
如果类型名称指定未知大小的数组，则大小由 6.7.8 中指定的初始值设定项列表确定，并且复合文字的类型是完整数组类型的类型。
否则（当类型名称指定对象类型时），复合文字的类型是类型名称指定的类型。
无论哪种情况，结果都是左值。

6
复合文字的值是由初始值设定项列表初始化的未命名对象的值。
如果复合文字出现在函数体之外，则该对象具有静态存储持续时间；
否则，它具有与封闭块关联的自动存储持续时间。

7
6.7.8 中初始化列表的所有语义规则和约束都适用于复合文字。

8
字符串文字和具有 `const` 限定类型的复合文字不需要指定不同的对象。

9
示例 1 文件范围定义

```c
int *p = (int [])  {2, 4};
```

将 `p` 初始化为指向两个 `int` 数组的第一个元素，第一个值为 `2`，第二个值为 `4`。
该复合文字中的表达式必须是常量。
未命名对象具有静态存储持续时间。

10
示例 2
相比之下，在

```c
void f(void)
{
    int *p;
    /*...*/
    p = (int [2]){*p};
    /*...*/
}
```

p 被赋予两个 int 数组的第一个元素的地址，第一个元素的值是 p 之前指向的，第二个元素的值为零。
该复合文字中的表达式不必是常量。
未命名对象具有自动存储期限。

11

EXAMPLE 3
具有指定的初始值设定项可以与复合文字组合。
使用复合文字创建的结构对象可以传递给函数，而不依赖于成员顺序：

```c
drawline((struct point){.x=1, .y=1}, (struct point){.x=3, .y=4});
```

或者，如果“drawline”需要指向“struct point”的指针：

```c
drawline(&(struct point){.x=1, .y=1}, &(struct point){.x=3, .y=4});
```

12
EXAMPLE 4

只读复合文字可以通过如下结构指定：

```c
(const float []){1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6}
```

13
EXAMPLE 5

以下三种表达方式具有不同的含义：

```c
"/tmp/fileXXXXXX"
(char []){"/tmp/fileXXXXXX"}
(const char []){"/tmp/fileXXXXXX"}
```

第一个始终具有静态存储持续时间并具有 `char` 类型数组，但不需要可修改；
最后两个在函数体内出现时具有自动存储持续时间，并且这两个中的第一个是可修改的。

14
EXAMPLE 6
与字符串文字一样，`const` 限定的复合文字可以放入只读内存中，甚至可以共享。
例如，

```c
(const char []){"abc"} == "abc"
```

如果文字的存储是共享的，则可能会产生 1。

15
EXAMPLE 7

由于复合文字是未命名的，因此单个复合文字无法指定循环链接的对象。
例如，无法编写可用作函数参数的自引用复合文字来代替下面的命名对象 `endless_zeros`：

```c
struct int_list { int car; struct int_list *cdr; };
struct int_list endless_zeros = {0, &endless_zeros};
eval(endless_zeros);
```

16
EXAMPLE 8
每个复合文字在给定范围内仅创建一个对象：

```c
struct s { int i; };
int f (void)
{
    struct s *p = 0, *q;
    int j = 0;
again:
    q = p, p = &((struct s){ j++ });
    if (j < 2) goto again;
    return p == q && q->i == 1;
}
```

函数 f() 始终返回值 1。

17
请注意，如果使用迭代语句而不是显式 goto 和标记语句，则未命名对象的生命周期将仅为循环体，并且在下次进入 p 时将具有不确定的值，这将导致未定义的行为。

Forward references: type names (6.7.6), initialization (6.7.8).
