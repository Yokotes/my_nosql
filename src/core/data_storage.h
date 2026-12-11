#pragma once

#include "key_storage.h"
#include "chunk.h"

#define CCHUNK_POOL_MIN_CAP 50

typedef struct {
  Cons_Chunk *all_chunks;
  Cons_Chunk *free_chunks;
  size_t capacity;
} Cons_Chunk_Pool;

typedef struct {
  // Struct for storing keys
  Key_Storage ks;

  // Pool for consistant data a.k.a int, double, etc;
  Cons_Chunk_Pool cch_p;
} Data_Storage;

void ds_init(Data_Storage *);

char *ds_append_key(Data_Storage *, const char *);

Cons_Chunk *ds_append_cons_value(Data_Storage *, void *, Value_Type);

void ds_remove_cons_value(Data_Storage *, Cons_Chunk *);

void ds_free(Data_Storage *);
