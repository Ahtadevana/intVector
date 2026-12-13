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
