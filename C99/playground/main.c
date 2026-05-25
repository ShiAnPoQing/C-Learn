#include <stdio.h>
/*
argc —— 表示有多少个命令行参数；
argv —— 每个元素指向一个字符串，也就是每个参数

argv[0] 是程序名
argv[1] 到 argv[argc-1] 是命令行参数

- argc 非负数
- argv[argc] 应为空指针

int main(int argc, char *argv[]) {
    return 0
}

return 0 same as exit(0)

OS收到状态值
- 0   成功
- 非0 出错

 */

/*
$gcc -o main main.c

$./main hello world

参数个数： 3
argv[0] = ./main
argv[1] = hello
argv[2] = world
*/
int main(int argc, char *argv[]) {
  int x;
  (int){x = 1} = 2;
  printf("%d", x);

  // printf("参数个数： %d\n", argc);
  // for (int i = 0; i < argc; i++) {
  //   printf("argv[%d] = %s\n", i, argv[i]);
  // }
  return 0;
}
