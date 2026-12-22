#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>
#include <stddef.h>

#define BUCKET_SIZE 10
#define HASH_MAP_MIN_CAP 5
#define SEED 1
#define KEY_SIZE 64
#define VALUE_SIZE 256

#define LOAD_FACTOR(hm) ((double)(hm)->stored / ((hm)->capacity * BUCKET_SIZE))

#define IS_PTR_IN_RANGE(ptr, range_ptr) ((void *)(ptr) < (void *)(range_ptr))

#define FOREACH_ENTRY(bucket, entry)                            \
  for((entry) = &(bucket)->entries[0];                          \
    IS_PTR_IN_RANGE(entry, (bucket)->entries + (bucket)->count);\
    (entry)++)

#define FOREACH_BUCKET(hm, bucket)                            \
  for((bucket) = (hm)->buckets;                               \
      IS_PTR_IN_RANGE(bucket, (hm)->buckets + (hm)->capacity);\
      (bucket)++)

#define IS_LAST_ENTRY(bucket, entry) ((void *)(entry) == (void *)((bucket)->entries + (bucket)->count - 1))

typedef struct Hash_Map_str Hash_Map;

typedef union Value {
  char data[VALUE_SIZE];
  Hash_Map *child;
} Value;

typedef struct {
  char key[KEY_SIZE];
  Value value;
  bool has_child;
} Entry;

typedef struct {
  Entry entries[BUCKET_SIZE];
  size_t count;
} Bucket;

typedef struct Hash_Map_str{
  Bucket *buckets;
  size_t stored;
  size_t capacity;
  bool is_array;
  Hash_Map *next;
} Hash_Map;

void hashmap_init(Hash_Map *); 

Entry *hashmap_get_entry(Hash_Map *, const char *); 

void hashmap_set_value(Hash_Map *, const char *, const char *); 

void hashmap_set_child(Hash_Map *, const char *, Hash_Map *);

void hashmap_remove_entry(Hash_Map *, const char *);

void hashmap_free(Hash_Map *); 

#endif // HASH_MAP_H

