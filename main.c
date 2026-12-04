#include "intVec.h"
#include <stdint.h>
#include <stdio.h>
#define T(X) printf("%p, %zu, %zu\n", X.base, X.size, X.cap)

int main() {
  Vec v = {0};

  vec_pushback(&v, 0);
  vec_pushback(&v, 10);
  Vec_Err err = vec_pushback(&v, 99);

  printf("%d\n", err);
  vec_print(&v);

  T(v);

  vec_destroy(&v);
  return 0;
}
