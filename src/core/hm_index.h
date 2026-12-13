#ifndef HM_INDEX_H
#define HM_INDEX_H

#include <stddef.h>
#include "data_storage/chunk.h"

#define HASH_MAP_MIN_SIZE 5
#define BUCKET_SIZE 10
#define SEED 1

#define CALC_LOAD_FACTOR(hm_index) ((double)(hm_index)->stored / ((hm_index)->capacity * BUCKET_SIZE))

#define IS_PTR_IN_RANGE(ptr, range_ptr) ((void *)(ptr) < (void *)(range_ptr))

#define FOREACH_ENTRY(bucket, entry)                            \
  for((entry) = &(bucket)->entries[0];                          \
    IS_PTR_IN_RANGE(entry, (bucket)->entries + (bucket)->count);\
    (entry)++)

#define FOREACH_BUCKET(hm_index, bucket)                                  \
  for((bucket) = (hm_index)->buckets;                                     \
      IS_PTR_IN_RANGE(bucket, (hm_index)->buckets + (hm_index)->capacity);\
      (bucket)++)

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

#endif // HM_INDEX_H
