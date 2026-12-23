#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "hash/murmur3.h"
#include "hashmap.h"

// PRIVATE THINGS
size_t hashmap_get_index(Hash_Map *hm, const char *key) {
  char buf[128];

  MurmurHash3_x64_128(key, strlen(key), SEED, &buf);

  return (size_t)(*buf) % hm->capacity;
}

void hashmap_resize(Hash_Map *hm) {
  size_t new_cap = hm->capacity * 2;
  size_t index;
  Bucket *old_b, *new_b, *new_buckets;
  Entry *entry; 

  new_buckets = malloc(new_cap * sizeof(Bucket));
  
  if (new_buckets == NULL) {
    printf("hashmap_resize: cannot allocate memory for new buckets!\n");
    exit(1);
  }
  
  FOREACH_BUCKET(hm, old_b) {
    FOREACH_ENTRY(old_b, entry) {
      index = hashmap_get_index(hm, entry->key);

      new_b = &new_buckets[index];
      new_b->entries[new_b->count++] = *entry;
    }
  }

  free(hm->buckets);
  hm->buckets = new_buckets;
  hm->capacity = new_cap;
}

// PUBLIC API
void hashmap_init(Hash_Map *hm) {
  hm->capacity = HASH_MAP_MIN_CAP;
  hm->stored = 0;
  hm->buckets = malloc(hm->capacity * sizeof(Bucket));
  hm->is_array = false;
  hm->next = NULL;

  if (hm->buckets == NULL) {
    printf("hashmap_init: cannot allocate memory for hashmap!\n");
    exit(1);
  }
}

Entry *hashmap_get_entry(Hash_Map *hm, const char *key) {
  Bucket *bucket;
  Entry *entry;
  size_t index = hashmap_get_index(hm, key);

  bucket = &hm->buckets[index];

  FOREACH_ENTRY(bucket, entry) {
    if (strcmp(entry->key, key) == 0) return entry;
  }

  return NULL;
}

void hashmap_set_value(Hash_Map *hm, const char *key, const char *value) {
  Bucket *bucket;
  Entry *entry = hashmap_get_entry(hm, key); 
  size_t index;

  if (strlen(key) > KEY_SIZE - 1) {
    printf("hashmap_set_value: key size is larger than %d - 1 terminating null byte\n", KEY_SIZE);
    exit(1);
  }
  
  if (strlen(value) > VALUE_SIZE - 1) {
    printf("hashmap_set_value: value size is larger than %d - 1 terminating null byte\n", VALUE_SIZE);
    exit(1);
  } 

  // Create new if there is no entry;
  if (entry == NULL) {
    index = hashmap_get_index(hm, key);
    bucket = &hm->buckets[index];
    entry = &bucket->entries[bucket->count++];
    
    strcpy(entry->key, key);
    strcpy(entry->value.data, value);
   
    entry->has_child = false;
    hm->stored++;
    
    // If load factor is larger than 0.7 or one of buckets if full, resize hashmap;
    if (LOAD_FACTOR(hm) > 0.7 || bucket->count == BUCKET_SIZE)
      hashmap_resize(hm);  
    
    return;
  }
  
  // Change entry if it exists;
  entry->has_child = false;
  strcpy(entry->value.data, value);
}

void hashmap_set_child(Hash_Map *hm, const char *key, Hash_Map *child) {
  size_t index;
  Bucket *bucket;
  Entry *entry = hashmap_get_entry(hm, key);
  
  if (strlen(key) > KEY_SIZE - 1) {
    printf("hashmap_set_child: key size is larger than %d - 1 terminating null byte\n", KEY_SIZE);
    exit(1);
  }
  
  if (entry == NULL) {
    index = hashmap_get_index(hm, key);
    bucket = &hm->buckets[index];
    entry = &bucket->entries[bucket->count++];
    
    strcpy(entry->key, key);

    entry->value.child = child;
    entry->has_child = true;
    hm->stored++;

    // If load factor is larger than 0.7 or one of buckets if full, resize hashmap;
    if (LOAD_FACTOR(hm) > 0.7 || bucket->count == BUCKET_SIZE)
      hashmap_resize(hm);  
    
    return;
  }

  entry->value.child = child; 
  entry->has_child = true;
}

// TODO: Free subhashmap when entry that contains it removed, or come up with something;
void hashmap_remove_entry(Hash_Map *hm, const char *key) {
  size_t index = hashmap_get_index(hm, key);
  Bucket *bucket = &hm->buckets[index];
  Entry *entry = hashmap_get_entry(hm, key);

  if (entry == NULL) {
    printf("hashmap_remove_entry: entry with key \"%s\" not found!\n", key);
    exit(1);
  }

  for (; IS_PTR_IN_RANGE(entry, bucket->entries + bucket->count - 1); entry++)
    *entry = *(entry + 1);
  
  memset(entry, 0, sizeof(*entry));
  bucket->count--;
  hm->stored--;
}

void hashmap_free(Hash_Map *hm) {
  Hash_Map *tmp;

  while(hm->next != NULL) {
    tmp = hm->next;
    hm->next = tmp->next;

    free(tmp->buckets);
    free(tmp);
  }

  free(hm->buckets);

  hm->capacity = 0;
  hm->stored = 0;
  hm->buckets = NULL;
  hm->next = NULL;
}
