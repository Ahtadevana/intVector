#ifndef INT_VECTOR_H
#define INT_VECTOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
  int *base;
  size_t size;
  size_t cap;
} Vec;

int vec_init(Vec *vec, size_t init_size);
void vec_destroy(Vec *vec);

int vec_reserve(Vec *vec, size_t new_cap);
int vec_shrink(Vec *vec, size_t new_cap);

int vec_pushback(Vec *vec, int data);
int vec_insert_at(Vec *vec, size_t index, int data);
int vec_set(Vec *vec, size_t index, int data);

int vec_popback(Vec *vec);
int vec_clear(Vec *vec);
int vec_remove_at(Vec *vec, size_t index);

int vec_get_at(const Vec *vec, size_t index, int *result);

void vec_print(const Vec *vec);

bool vec_is_empty(const Vec *vec);

#endif // !INT_VECTOR_H
