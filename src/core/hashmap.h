#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>
#include <stddef.h>

#define BUCKET_SIZE 10
#define HASH_MAP_MIN_CAP 5
#define SEED 1
#define KEY_SIZE 128
#define VALUE_SIZE 512

#define LOAD_FACTOR(hm) ((double)(hm)->stored / (hm)->capacity)

#define IS_PTR_IN_RANGE(ptr, range_ptr) ((void *)(ptr) < (void *)(range_ptr))

#define FOREACH_ENTRY(bucket, entry)                            \
  for((entry) = &(bucket)->entries[0];                          \
    IS_PTR_IN_RANGE(entry, (bucket)->entries + (bucket)->count);\
    (entry)++)

#define FOREACH_BUCKET(hm, bucket)                            \
  for((bucket) = (hm)->buckets;                               \
      IS_PTR_IN_RANGE(bucket, (hm)->buckets + (hm)->capacity);\
      (bucket)++)

typedef struct {
  char key[KEY_SIZE];
  char value[VALUE_SIZE];
  bool has_child;
} Entry;

typedef struct {
  Entry entries[BUCKET_SIZE];
  size_t count;
} Bucket;

typedef struct {
  Bucket *buckets;
  size_t stored;
  size_t capacity;
} Hash_Map;

void hashmap_init(Hash_Map *); 

Entry *hashmap_get_value(Hash_Map *, const char *); 

void hashmap_set_value(Hash_Map *, const char *, const char *); 

void hashmap_remove_value(Hash_Map *, const char *);

void hashmap_free(Hash_Map *); 

#endif // HASH_MAP_H

