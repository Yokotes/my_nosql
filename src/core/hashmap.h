#pragma once

#include <stddef.h>
#include "key_storage.h"
#include "entry.h"

#define HASH_MAP_MIN_SIZE 5
#define BUCKET_SIZE 10
#define SEED 1

typedef struct {
  Entry entries[BUCKET_SIZE];
  size_t count;
} Bucket;

typedef struct {
  Bucket *buckets;
  Key_Storage key_storage;
  size_t capacity;
  size_t stored;
  double load_factor;
} Hash_Map;

void hash_map_init(Hash_Map *);

void hash_map_set(Hash_Map *, const char *, const void *, Value_Type); 

Entry *hash_map_get(Hash_Map *, const char *);

void hash_map_remove(Hash_Map *, const char *);

void hash_map_destroy(Hash_Map *);

void hash_map_dump(Hash_Map *);
