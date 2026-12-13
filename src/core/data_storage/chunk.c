#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include "chunk.h"

void cchunk_pool_init(Cons_Chunk_Pool *pool) {
  Cons_Chunk *cchunk;

  pool->capacity = CCHUNK_POOL_MIN_CAP;
  pool->all_chunks = malloc(pool->capacity * sizeof(Cons_Chunk));
  pool->free_chunks = NULL;  

  if (pool->all_chunks == NULL) {
    printf("cchunk_pool_init: Cannot allocate memory for size consistant chunks!\n");
    exit(1);
  }

  // Setting linked list of free cchunks
  for (size_t i = 0; i < pool->capacity; i++) {
    cchunk = pool->all_chunks + sizeof(Cons_Chunk) * i;
    
    cchunk->next = pool->free_chunks;
    pool->free_chunks = cchunk; 
  } 
}

Cons_Chunk *cchunk_pool_alloc(Cons_Chunk_Pool *pool) {
  Cons_Chunk *cchunk;

  if (pool->free_chunks == NULL) {
    // TODO: Add realloc fn;
    return NULL;
  }

  // Getting free cchunk from pool;  
  cchunk = pool->free_chunks;
  pool->free_chunks = cchunk->next;

  cchunk->next = NULL;

  return cchunk;
}

void cchunk_pool_free(Cons_Chunk_Pool *pool) {
  free(pool->all_chunks);

  pool->all_chunks = NULL;
  pool->free_chunks = NULL;
  pool->capacity = 0;
}

