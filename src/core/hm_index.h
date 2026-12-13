#pragma once

#include <stddef.h>
#include "chunk.h"

#define HASH_MAP_MIN_SIZE 5
#define BUCKET_SIZE 10
#define SEED 1

typedef struct {
  const char *key;
  Cons_Chunk *value;
} Entry;

typedef struct {
  Entry entries[BUCKET_SIZE];
  size_t count;
} Bucket;

typedef struct {
  Bucket *buckets;
  size_t capacity;
  size_t stored;
  double load_factor;
} Hash_Map_Index;

void hm_index_init(Hash_Map_Index *);

void hm_index_set(Hash_Map_Index *, const char *, Cons_Chunk *); 

void hm_index_append(Hash_Map_Index *, const char *, Cons_Chunk *); 

Entry *hm_index_get(Hash_Map_Index *, const char *);

void hm_index_remove(Hash_Map_Index *, const char *);

void hm_index_free(Hash_Map_Index *);

void hm_index_dump(Hash_Map_Index *);
