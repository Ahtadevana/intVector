#include "intVec.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

Vec_Err vec_init(Vec *vec, size_t init_size) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base != NULL)
    return VEC_BASE_ALREADY_INIT;

  if (init_size == 0)
    return VEC_OK;

  if (init_size > SIZE_MAX / sizeof *vec->base)
    return VEC_SIZE_T_OVERFLOW;

  vec->base = malloc(init_size * sizeof *vec->base);
  if (vec->base == NULL)
    return VEC_BAD_ALLOC;

  vec->size = 0;
  vec->cap = init_size;

  return VEC_OK;
}

void vec_destroy(Vec *vec) {
  if (vec == NULL)
    return;

  free(vec->base);
  vec->base = NULL;

  vec->size = vec->cap = 0;
}

Vec_Err vec_reserve(Vec *vec, size_t new_cap) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (new_cap <= vec->cap)
    return VEC_OK;

  if (vec->base == NULL) {
    Vec_Err err = vec_init(vec, new_cap);
    if (err != VEC_OK)
      return err;
  } else {
    if (new_cap > SIZE_MAX / sizeof *vec->base)
      return VEC_SIZE_T_OVERFLOW;

    const size_t alloc_size = new_cap * sizeof *vec->base;

    int *new_base = realloc(vec->base, alloc_size);
    if (new_base == NULL)
      return VEC_BAD_REALLOC;

    vec->base = new_base;
    vec->cap = new_cap;
  }
  return VEC_OK;
}

// TODO: fix to shrink_to_fit
// TODO: new_cap 0 is perfectly FINE? no.
// TODO: size_t overflow
Vec_Err vec_shrink(Vec *vec, size_t new_cap) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (new_cap >= vec->cap)
    return VEC_OK;

  const size_t alloc_size = new_cap * sizeof *vec->base;

  int *new_base = realloc(vec->base, alloc_size);
  if (new_base == NULL)
    return VEC_BAD_REALLOC;

  vec->base = new_base;
  vec->size = new_cap < vec->size ? new_cap : vec->size;
  vec->cap = new_cap;

  return VEC_OK;
}

Vec_Err vec_pushback(Vec *vec, int data) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL) {
    Vec_Err err = vec_init(vec, 1);
    if (err != VEC_OK)
      return err;
  }
  if (vec->size == vec->cap) {
    if (vec->cap > SIZE_MAX / 2)
      return VEC_SIZE_T_OVERFLOW;

    const size_t new_cap = vec->cap * 2;

    if (new_cap > SIZE_MAX / sizeof *vec->base)
      return VEC_SIZE_T_OVERFLOW;

    const size_t alloc_size = new_cap * sizeof *vec->base;

    int *new_base = realloc(vec->base, alloc_size);
    if (new_base == NULL)
      return VEC_BAD_REALLOC;

    vec->base = new_base;
    vec->cap = new_cap;
  }
  vec->base[vec->size++] = data;

  return VEC_OK;
}

Vec_Err vec_insert_at(Vec *vec, size_t index, int data) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL) {
    if (index != 0)
      return VEC_INDEX_OUT_OF_BOUNDS;

    Vec_Err err = vec_pushback(vec, data);
    if (err != VEC_OK)
      return err;

    return VEC_OK;
  }
  if (index > vec->size)
    return VEC_INDEX_OUT_OF_BOUNDS;

  if (vec->size == index) {
    Vec_Err err = vec_pushback(vec, data);
    if (err != VEC_OK)
      return err;

    return VEC_OK;
  }
  if (vec->size == vec->cap) {
    if (vec->cap > SIZE_MAX / 2)
      return VEC_SIZE_T_OVERFLOW;

    const size_t new_cap = vec->cap * 2;

    if (new_cap > SIZE_MAX / sizeof *vec->base)
      return VEC_SIZE_T_OVERFLOW;

    const size_t alloc_size = new_cap * sizeof *vec->base;

    int *new_base = realloc(vec->base, alloc_size);
    if (new_base == NULL)
      return VEC_BAD_REALLOC;

    vec->base = new_base;
    vec->cap = new_cap;
  }
  size_t shift_idx = vec->size;
  for (; shift_idx > index; --shift_idx)
    vec->base[shift_idx] = vec->base[shift_idx - 1];

  vec->base[shift_idx] = data;
  vec->size++;

  return VEC_OK;
}

Vec_Err vec_set(Vec *vec, size_t index, int data) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (index >= vec->size)
    return VEC_INDEX_OUT_OF_BOUNDS;

  vec->base[index] = data;
  return VEC_OK;
}

Vec_Err vec_popback(Vec *vec) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (vec->size == 0)
    return VEC_ALREADY_EMPTY;

  vec->size--;
  return VEC_OK;
}

Vec_Err vec_clear(Vec *vec) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (vec->size == 0)
    return VEC_ALREADY_EMPTY;

  vec->size = 0;
  return 0;
}

Vec_Err vec_remove_at(Vec *vec, size_t index) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (vec->size == 0)
    return VEC_ALREADY_EMPTY;

  if (index >= vec->size)
    return VEC_INDEX_OUT_OF_BOUNDS;

  if (index == vec->size - 1) {
    vec->size--;
    return VEC_OK;
  }

  for (size_t shift_idx = index; shift_idx < vec->size - 1; ++shift_idx)
    vec->base[shift_idx] = vec->base[shift_idx + 1];

  vec->size--;
  return VEC_OK;
}

Vec_Err vec_get_at(const Vec *vec, size_t index, int *result) {
  if (vec == NULL)
    return VEC_IS_NULL;

  if (vec->base == NULL)
    return VEC_BASE_UNINITIALIZED;

  if (result == NULL)
    return VEC_NULL_ARG;

  if (index >= vec->size)
    return VEC_INDEX_OUT_OF_BOUNDS;

  *result = vec->base[index];
  return 0;
}

void vec_print(const Vec *vec) {
  if (vec == NULL) {
    printf("NULL\n");
    return;
  }
  if (vec->base == NULL) {
    printf("<uninitialized>\n");
    return;
  }
  printf("[ ");
  for (size_t i = 0; i < vec->size; ++i) {
    printf("%d ", vec->base[i]);
  }
  printf("]\n");
}

bool vec_is_empty(const Vec *vec) { return vec == NULL || vec->size == 0; }
