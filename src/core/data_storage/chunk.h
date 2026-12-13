#ifndef CHUNK_H
#define CHUNK_H

#include <stddef.h>

#define CCHUNK_POOL_MIN_CAP 50

typedef enum {
  T_NULL,
  T_INT,
  T_DOUBLE,
  T_CHAR,
} Value_Type;

typedef struct Cons_Chunk {
  struct Cons_Chunk *next;
  Value_Type type;
  union {
    char c_val;
    long long i_val;
    long double d_val;
  } data;
} Cons_Chunk;

typedef struct {
  Cons_Chunk *all_chunks;
  Cons_Chunk *free_chunks;
  size_t capacity;
} Cons_Chunk_Pool;

void cchunk_pool_init(Cons_Chunk_Pool *); 

Cons_Chunk *cchunk_pool_alloc(Cons_Chunk_Pool *); 

void cchunk_pool_free(Cons_Chunk_Pool *); 

#endif // CHUNK_H
