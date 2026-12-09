#ifndef INT_VECTOR_H
#define INT_VECTOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
  int *base;
  size_t size;
  size_t cap;
} Vec;

typedef enum {
  VEC_OK = 0,
  VEC_IS_NULL,
  VEC_BASE_UNINITIALIZED,
  VEC_BASE_ALREADY_INIT,
  VEC_ALREADY_EMPTY,
  VEC_SIZE_T_OVERFLOW,
  VEC_INDEX_OUT_OF_BOUNDS,
  VEC_BAD_ALLOC,
  VEC_BAD_REALLOC,
  VEC_NULL_ARG,
} Vec_Err;

Vec_Err vec_init(Vec *vec, size_t init_size);
void vec_destroy(Vec *vec);

Vec_Err vec_reserve(Vec *vec, size_t new_cap);
Vec_Err vec_shrink(Vec *vec, size_t new_cap);

Vec_Err vec_pushback(Vec *vec, int data);
Vec_Err vec_insert_at(Vec *vec, size_t index, int data);
Vec_Err vec_set(Vec *vec, size_t index, int data);

Vec_Err vec_popback(Vec *vec);
Vec_Err vec_clear(Vec *vec);
Vec_Err vec_remove_at(Vec *vec, size_t index);

Vec_Err vec_get_at(const Vec *vec, size_t index, int *result);

void vec_print(const Vec *vec);

bool vec_is_empty(const Vec *vec);

#endif // !INT_VECTOR_H
