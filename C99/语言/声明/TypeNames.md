# Type Names 6.7.6

Synatx

1

```
type-name:
    specifier-qualifier-list abstract-declarator_opt 说明符限定符列表, 抽象声明符_opt

abstract-declarator:
    pointer
    pointer_opt direct-abstract-declarator

direct-abstract-declarator:
    ( abstract-declarator )
    direct-abstract-declarator_opt [ assignment-expression_opt ]
    direct-abstract-declarator_opt [*]
    direct-abstract-declarator_opt ( parameter-type-list_opt )
```

```c
int x;
(int) {x=1} =  1;
```
