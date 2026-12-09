#include "intVec.h"
#include <stdint.h>
#include <stdio.h>
#define T(v) printf("%p, %zu, %zu\n", (void *)v.base, v.size, v.cap)

int main() {
  Vec v = {0};

  vec_pushback(&v, 0);
  vec_pushback(&v, 10);
  vec_pushback(&v, 20);
  vec_pushback(&v, 30);
  vec_pushback(&v, 40);
  vec_pushback(&v, 50);

  vec_print(&v);
  T(v);

  Vec_Err err = vec_remove_at(&v, 5);
  err = vec_remove_at(&v, 4);
  err = vec_remove_at(&v, 3);
  err = vec_remove_at(&v, 2);
  err = vec_remove_at(&v, 1);

  printf("%d\n", err);

  vec_print(&v);
  T(v);

  vec_destroy(&v);
  return 0;
}
