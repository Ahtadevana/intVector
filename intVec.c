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
  if (vec == NULL || vec->base == NULL)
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

int vec_shrink(Vec *vec, size_t new_cap) {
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

int vec_pushback(Vec *vec, int data) {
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

// TODO: vec_insert_at wrong overflow check
// TODO: vec_insert_at dont reject insertion at the end
// TODO: vec_insert_at dont cast size_t to int
int vec_insert_at(Vec *vec, size_t index, int data) {
  if (vec == NULL || vec->base == NULL)
    return -1;

  if (index >= vec->size)
    return -1;

  if (vec->size == vec->cap) {
    if (vec->cap * 2 / SIZE_MAX * sizeof *vec->base)
      return -1;

    const size_t new_cap = vec->cap * 2;
    const size_t alloc_size = new_cap * sizeof *vec->base;

    int *new_base = realloc(vec->base, alloc_size);
    if (new_base == NULL)
      return -1;
    vec->base = new_base;

    vec->cap = new_cap;
  }

  int i = vec->size;
  for (; i > index; --i) {
    vec->base[i] = vec->base[i - 1];
  }
  vec->base[i] = data;
  vec->size++;

  return 0;
}

int vec_set(Vec *vec, size_t index, int data) {
  if (vec == NULL || vec->base == NULL)
    return -1;

  if (index >= vec->size)
    return -1;

  vec->base[index] = data;
  return 0;
}

int vec_popback(Vec *vec) {
  if (vec == NULL || vec->base == NULL || vec->size == 0)
    return -1;

  vec->size--;
  return 0;
}

int vec_clear(Vec *vec) {
  if (vec == NULL || vec->base == NULL || vec->size == 0)
    return -1;

  vec->size = 0;
  return 0;
}

// TODO: unnecessary iteration
int vec_remove_at(Vec *vec, size_t index) {
  if (vec == NULL || vec->base == NULL)
    return -1;

  if (index >= vec->size)
    return -1;

  for (size_t i = 0; i + 1 < vec->size; ++i) {
    if (i >= index)
      vec->base[i] = vec->base[i + 1];
  }
  vec->size--;

  return 0;
}

int vec_get_at(const Vec *vec, size_t index, int *result) {
  if (vec == NULL || vec->base == NULL)
    return -1;

  if (index >= vec->size)
    return -1;

  if (result == NULL)
    return -1;

  *result = vec->base[index];
  return 0;
}

void vec_print(const Vec *vec) {
  if (vec == NULL) {
    printf("NULL\n");
    return;
  }

  if (vec->base == NULL) {
    printf("[]NULL\n");
    return;
  }

  printf("[ ");
  for (size_t i = 0; i < vec->size; ++i) {
    printf("%d ", vec->base[i]);
  }
  printf("]\n");
}

bool vec_is_empty(const Vec *vec) { return vec->size == 0; }
