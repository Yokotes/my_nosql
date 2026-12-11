#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "key_storage.h"
#include "chunk.h"
#include "data_storage.h"

// Private things
void cchunk_pool_init(Cons_Chunk_Pool *cch_p) {
  Cons_Chunk *cchunk;

  cch_p->capacity = CCHUNK_POOL_MIN_CAP;
  cch_p->all_chunks = malloc(cch_p->capacity * sizeof(Cons_Chunk));
  cch_p->free_chunks = NULL;  

  if (cch_p->all_chunks == NULL) {
    printf("cchunk_pool_init: Cannot allocate memory for size consistant chunks!\n");
    exit(1);
  }

  // Setting linked list of free cchunks
  for (size_t i = 0; i < cch_p->capacity; i++) {
    cchunk = cch_p->all_chunks + sizeof(Cons_Chunk) * i;
    
    cchunk->next = cch_p->free_chunks;
    cch_p->free_chunks = cchunk; 
  } 
}

Cons_Chunk *cchunk_pool_alloc(Cons_Chunk_Pool *cch_p) {
  Cons_Chunk *cchunk;

  if (cch_p->free_chunks == NULL) {
    // TODO: Add realloc fn;
    return NULL;
  }

  // Getting free cchunk from pool;  
  cchunk = cch_p->free_chunks;
  cch_p->free_chunks = cchunk->next;

  cchunk->next = NULL;

  return cchunk;
}

void cchunk_pool_free(Cons_Chunk_Pool *cch_p) {
  free(cch_p->all_chunks);

  cch_p->all_chunks = NULL;
  cch_p->free_chunks = NULL;
  cch_p->capacity = 0;
}

// Public API
void ds_init(Data_Storage *ds) {
  key_storage_init(&ds->ks);
  cchunk_pool_init(&ds->cch_p);
}

char *ds_append_key(Data_Storage *ds, const char *key) {
  // TODO: Paste key_storage imp of write fn;
  return key_storage_write(&ds->ks, key);
}

Cons_Chunk *ds_append_cons_value(Data_Storage *ds, void *data, Value_Type type) {
  Cons_Chunk *cchunk = cchunk_pool_alloc(&ds->cch_p);

  // Setting cchunk value;
  cchunk->type = type;
  switch(type) {
    case T_NULL:
    break;
    case T_INT:
      cchunk->data.i_val = *(long long *) data;
    break;
    case T_DOUBLE:
      cchunk->data.d_val = *(double *) data;
    break;
    case T_CHAR:
      cchunk->data.c_val = *(char *) data;
    break;
  }

  return cchunk;
}

void ds_remove_cons_value(Data_Storage *ds, Cons_Chunk *cchunk) {
  Cons_Chunk *first_chunk = ds->cch_p.free_chunks;

  memset(&cchunk->data, 0, sizeof(cchunk->data));
  cchunk->type = T_NULL;
  cchunk->next = first_chunk;

  ds->cch_p.free_chunks = cchunk;
}

void ds_free(Data_Storage *ds) {
  key_storage_free(&ds->ks);
  cchunk_pool_free(&ds->cch_p);
}
