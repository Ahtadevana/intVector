#include "intVec.h"
#include <stdio.h>
#define LOG(X) printf("%zu, %zu\n", X.size, X.cap)

int main() {
  Vec v = {0};

  vec_init(&v, 2);
  vec_pushback(&v, 10);
  vec_pushback(&v, 20);
  vec_insert_at(&v, 0, 99);
  vec_insert_at(&v, 0, 99);
  vec_insert_at(&v, 0, 99);

  vec_print(&v);

  LOG(v);

  vec_destroy(&v);

  return 0;
}
