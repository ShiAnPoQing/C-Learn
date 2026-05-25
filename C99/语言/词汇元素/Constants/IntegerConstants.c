#include <limits.h>
#include <stdio.h>

void f() {}
int max();

int main(void) {
  printf("short\n");
  printf("  bytes : %zu\n", sizeof(short));
  printf("  min   : %d\n", SHRT_MIN);
  printf("  max   : %d\n\n", SHRT_MAX);
  printf("%llu\n", ULLONG_MAX);
  char w = 1;
  int sew = w;

  struct S;

  struct S *p; // S 只有声明，没有定义 → 不完整类型

  sizeof *p;
  int long unsigned b = 1;

  // unsigned long long a = 0ul;
  return 0;
}
