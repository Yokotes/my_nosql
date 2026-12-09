#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "murmur3.h"
#include "hashmap.h"
#include "entry.h"
#include "bucket.h"

#define CALC_LOAD_FACTOR(stored, cap) (((double)stored) / ((cap) * BUCKET_SIZE))

unsigned int find_index(const char *key, size_t cap) {
  char buf[128];

  MurmurHash3_x64_128(key, strlen(key), SEED, &buf);

  return (unsigned int)(*buf) % cap;
}

Bucket *hash_map_find_bucket(Hash_Map *hm, const char *key) {
  return &hm->buckets[find_index(key, hm->capacity)];
}


void hash_map_init(Hash_Map *hm) {
  Bucket *buckets, *b;

  // Init buckets
  buckets = malloc(HASH_MAP_MIN_SIZE * sizeof(Bucket));

  if (buckets == NULL) {
    printf("hash_map_init: Cannot allocate memory for hashmap!\n");
    exit(1);
  }

  hm->buckets = buckets;
  hm->capacity = HASH_MAP_MIN_SIZE;
  hm->stored = 0;
  hm->load_factor = 0;

  // Init key storages
  for (size_t i = 0; i < hm->capacity; i++) {
    b = &hm->buckets[i];
    key_storage_init(&b->key_storage);
  }
}

void hash_map_resize(Hash_Map *hm) {
  size_t new_cap = hm->capacity * 2;
  Bucket *old_b, *new_b, *new_buckets = malloc(new_cap * sizeof(Bucket));
  Entry *entry; 

  if (new_buckets == NULL) {
    printf("hash_map_resize: Cannot allocate memory!\n");
    exit(1);
  }
  
  for (size_t i = 0; i < hm->capacity; i++) {
    old_b = &hm->buckets[i];

    for (size_t j = 0; j < old_b->count; j++) {
      entry = &old_b->entries[j];
      
      new_b = &new_buckets[find_index(entry->key, new_cap)];
      new_b->entries[new_b->count++] = *entry;
    }
  }

  free(hm->buckets);
  hm->buckets = new_buckets;
  hm->capacity = new_cap;
  hm->load_factor = CALC_LOAD_FACTOR(hm->stored, hm->capacity); 
}

Entry *hash_map_get(Hash_Map *hm, const char *key) {
  Bucket *b = hash_map_find_bucket(hm, key);
  Entry *entry;
  
  for (size_t i = 0; i < b->count; i++) {
    entry = &(b->entries[i]);
    
    if (strcmp(entry->key, key) == 0) return entry;
  }

  return NULL;
}

void hash_map_set(Hash_Map *hm, const char* key, const void *data, Value_Type type) {
  Bucket *b;
  Entry *entry = hash_map_get(hm, key);
  
  if (entry == NULL) {
    Entry new_entry = {0};
    b = hash_map_find_bucket(hm, key);
  
    entry_set(&new_entry, data, type);
    bucket_set_entry(b, key, new_entry);

    hm->stored++;
    hm->load_factor = CALC_LOAD_FACTOR(hm->stored, hm->capacity);
  } else {
    entry_set(entry, data, type);
  }

  // If load_factor is large or bucket is full, resize hashmap
  if (hm->load_factor > 0.7 || b->count == BUCKET_SIZE) hash_map_resize(hm);
}

void hash_map_remove(Hash_Map *hm, const char *key) {
  Bucket *b = hash_map_find_bucket(hm, key);
  Entry *entry = NULL;
  size_t index;

  for (size_t i = 0; i < b->count; i++) {
    entry = &(b->entries[i]);
    index = i;
    
    if (strcmp(entry->key, key) == 0) break;
  }

  if (entry == NULL) {
    printf("hash_map_remove: Entry not found!\n");
    return;
  }
  
  bucket_remove_entry_at(b, index);
  hm->stored--;
}

void hash_map_destroy(Hash_Map *hm) {
  Bucket *b;

  for (size_t i = 0; i < hm->capacity; i++) {
    b = &hm->buckets[i]; 
    key_storage_free(&b->key_storage);
  }

  free(hm->buckets);
}

void hash_map_dump(Hash_Map *hm) {
  Bucket *b;

  printf("Hash_Map dump:\n");
  printf("  Capacity: %lu\n", hm->capacity);
  printf("  Stored: %lu\n", hm->stored);
  printf("  Load factor: %.2f\n", hm->load_factor);
  printf("  Entries:\n");

  for (size_t i = 0; i < hm->capacity; i++) {
    b = &hm->buckets[i];

    for (size_t j = 0; j < b->count; j++) {
      printf("    ");
      entry_dump(b->entries[j]);
    }
  }
}
