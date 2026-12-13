# IntVector

A simple dynamic array APIs used to store integers. For people who decided that using a non generic type dynamic array is somehow a good idea.

## Features
- Dynamically sized array
- Explicit custom error values
- Basic push, pop, search, and get functions 

## Requirements
- GCC or Clang
- C version: ≥c11
- Make

## Build & Compile
```
# build
git clone https://github.com/Ahtadevana/intVector/tree/main
cd intVector

# compile
make
```

## Usage
```
#include "intVec.h"
#include <stdio.h>

int main() {
  // must be 0 initialized
  Vec v = {0};

  // Usage
  vec_init(&v, 4);

  vec_pushback(&v, 10);
  vec_pushback(&v, 20);

  vec_pushback(&v, 30);
  vec_pushback(&v, 50);
  vec_pushback(&v, 69420); // resize

  vec_insert_at(&v, 3, 40);
  vec_set(&v, 0, 67);

  vec_popback(&v);
  vec_remove_at(&v, 0);

  vec_print(&v);

  // error handling
  Vec_Err err = vec_reserve(&v, 0);
  if (err != VEC_OK) {
    printf("Reserving 0 size err: %d\n", err);
  }

  vec_clear(&v);

  if (vec_is_empty(&v)) {
    printf("Vector is now empty\n");
  }
  vec_destroy(&v);

  vec_print(&v); // safe printing
  return 0;
}
```

## API
| Name | Purpose |
| :--- | :--- |
| vec_init(Vec *vec, size_t init_size) | Allocate vector on size |
| vec_destroy(Vec *vec); | Free the vector base |
| vec_reserve(Vec *vec, size_t new_cap) | Reserve size (must be above current capacity) |
| vec_shrink_to_fit(Vec *vec) | Shrink capacity to fit current size |
| vec_pushback(Vec *vec, int data) | Push int to the end |
| vec_insert_at(Vec *vec, size_t index, int data)  | Insert int at an index |
| vec_set(Vec *vec, size_t index, int data) | Replace an int at an index |
| vec_popback(Vec *vec) | Pop the last int |
| vec_clear(Vec *vec) | Clear all of the vector's contents |
| vec_remove_at(Vec *vec, size_t index) | Remove int at an index |
| vec_get_at(const Vec *vec, size_t index, int *result) | Get an int at an index |
| vec_print(const Vec *vec) | Display the vector |
| vec_is_empty(const Vec *vec) | true if empty getter |

## Design Decisions
### Implementation Choices:
- Vector growth size, my implementation currently doubles its capacity whenever reallocation is needed. Therefore best used for small vectors.
- Explicit error values, custom error values are currently stored under the `Vec_Err` enum. It is to specify certain caught errors, making it easier to debug.
- The struct `Vec` is the caller's responsibility, my implementation only responsible for initializing and maintaining the vector base. Therefore, zero-initialize `Vec` is advised.

### Restraints
- Must zero-initialize `Vec` beforehand. The `Vec` object is the caller's responsibility.
- A few under/overflow checks could still be bypassed. Avoid passing in `-1` or `SIZE_MAX + 1` arguments.
