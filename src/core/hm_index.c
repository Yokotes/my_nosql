#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "murmur3.h"
#include "hm_index.h"

#define CALC_LOAD_FACTOR(hm_index) ((double)(hm_index)->stored / ((hm_index)->capacity * BUCKET_SIZE))

// TODO: Fix macro; I dont know why itsnt working;
#define FOREACH_ENTRY(bucket, entry) for(size_t i = 0; i < (bucket)->count; (entry) = &((bucket)->entries[i]), i++)

// TODO: I guess this too...
#define FOREACH_BUCKET(hm_index, bucket) for(size_t i = 0; i < (hm_index)->capacity; (bucket) = &(hm_index)->buckets[i++])

// Private things
unsigned int find_index(const char *key, size_t cap) {
  char buf[128];

  MurmurHash3_x64_128(key, strlen(key), SEED, &buf);

  return (unsigned int)(*buf) % cap;
}

Bucket *hm_index_find_bucket(Hash_Map_Index *hm_index, const char *key) {
  size_t index = find_index(key, hm_index->capacity);

  return &hm_index->buckets[index];
}

void hm_index_resize(Hash_Map_Index *hm_index) {
  size_t new_cap = hm_index->capacity * 2;
  size_t index;
  Bucket *old_b, *new_b, *new_buckets;
  Entry *entry; 

  if ((new_buckets = malloc(new_cap * sizeof(Bucket))) == NULL) {
    printf("hm_index_resize: Cannot allocate memory!\n");
    exit(1);
  }
  
  FOREACH_BUCKET(hm_index, old_b) {
    FOREACH_ENTRY(old_b, entry) {
      index = find_index(entry->key, new_cap);

      new_b = &new_buckets[index];
      new_b->entries[new_b->count++] = *entry;
    }
  }

  free(hm_index->buckets);
  hm_index->buckets = new_buckets;
  hm_index->capacity = new_cap;
  hm_index->load_factor = CALC_LOAD_FACTOR(hm_index); 
}

void bucket_remove_entry_at(Bucket *b, size_t index) {
  // Remove entry by shifting others
  for (size_t i = index; i < b->count; i++) {
    Entry next = {0};

    if (i+1 < b->count) next = b->entries[i+1];

    b->entries[i] = next;
  }

  b->count--;
}

// Public API
void hm_index_init(Hash_Map_Index *hm_index) {
  hm_index->capacity = HASH_MAP_MIN_SIZE;
  hm_index->stored = 0;
  hm_index->load_factor = 0;
  hm_index->buckets = malloc(hm_index->capacity * sizeof(Bucket));

  if (hm_index->buckets == NULL) {
    printf("hm_index_init: Cannot allocate memory for hashmap!\n");
    exit(1);
  }
}

Entry *hm_index_get(Hash_Map_Index *hm_index, const char *key) {
  Bucket *b = hm_index_find_bucket(hm_index, key);
  Entry *entry;
  
  for (size_t i = 0; i < b->count; i++) {
    entry = &b->entries[i];

    if (strcmp(entry->key, key) == 0) return entry;
  }

  //FOREACH_ENTRY(b, entry) {
    //if (strcmp(entry->key, key) == 0) return entry;
  //}

  return NULL;
}

void hm_index_set(Hash_Map_Index *hm_index, const char* key, Cons_Chunk *value) {
  Entry *entry = hm_index_get(hm_index, key);
  
  if (entry == NULL) {
    printf("hm_index_set: Entry with key %s not found.\n", key);
    return;
  }
  
  entry->value = value; 
}

void hm_index_append(Hash_Map_Index *hm_index, const char *key, Cons_Chunk *value) {
  Bucket *b;
  Entry *entry = hm_index_get(hm_index, key);
  
  if (entry != NULL) {
    printf("hm_index_set: Entry with key %s already exists.\n", key);
    return;
  }
  
  b = hm_index_find_bucket(hm_index, key);
  entry = &b->entries[b->count++];

  entry->key = key;
  entry->value = value;

  hm_index->stored++;
  hm_index->load_factor = CALC_LOAD_FACTOR(hm_index);

  // If load_factor is large or bucket is full, resize hashmap
  if (hm_index->load_factor > 0.7 || b->count == BUCKET_SIZE) hm_index_resize(hm_index);
}

void hm_index_remove(Hash_Map_Index *hm_index, const char *key) {
  Bucket *b = hm_index_find_bucket(hm_index, key);
  Entry *entry = NULL;
  size_t index;

  FOREACH_ENTRY(b, entry) { 
    index = i;
    
    if (strcmp(entry->key, key) == 0) break;
  }

  bucket_remove_entry_at(b, index);

  hm_index->stored--;
  hm_index->load_factor = CALC_LOAD_FACTOR(hm_index);
}

void hm_index_free(Hash_Map_Index *hm_index) {
  free(hm_index->buckets);
  hm_index->buckets = NULL;
}

void hm_index_dump(Hash_Map_Index *hm_index) {
  printf("Hash_Map_Index %p dump:\n", (void *)hm_index);
  printf("  Capacity: %lu buckets * %u entries each = %lu total\n", hm_index->capacity, BUCKET_SIZE, hm_index->capacity * BUCKET_SIZE);
  printf("  Stored: %lu entries\n", hm_index->stored);
  printf("  Load factor: %.2f\n", hm_index->load_factor);
}
