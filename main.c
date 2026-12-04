#include "intVec.h"
#include <stdint.h>
#include <stdio.h>
#define T(X) printf("%ls, %zu, %zu\n", X.base, X.size, X.cap)

int main() {
  Vec v = {0};

  vec_pushback(&v, 10);
  vec_print(&v);

  vec_destroy(&v);
  vec_destroy(&v);
  vec_destroy(&v);
  vec_destroy(&v);
  vec_destroy(&v);

  return 0;
}
