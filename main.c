#include "intVec.h"
#include <stdint.h>
#include <stdio.h>
#define T(X) printf("%p, %zu, %zu\n", X.base, X.size, X.cap)

int main() {
  Vec v = {0};

  vec_init(&v, 12);

  vec_pushback(&v, 10);
  vec_pushback(&v, 20);
  vec_pushback(&v, 30);

  Vec_Err err = vec_reserve(&v, 1029841204);
  printf("%d\n", err);

  vec_destroy(&v);

  vec_print(&v);
  T(v);

  return 0;
}
