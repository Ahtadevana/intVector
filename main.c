#include "intVec.h"
#include <stdint.h>
#include <stdio.h>

int main() {
  Vec v = {0};

  vec_pushback(&v, 0);
  vec_pushback(&v, 10);

  Vec_Err err = vec_insert_at(&v, 1, 99);
  err = vec_set(&v, 1, 5);

  printf("%d\n", err);
  vec_print(&v);

  printf("%p, %zu, %zu\n", (void *)v.base, v.size, v.cap);

  vec_destroy(&v);
  return 0;
}
