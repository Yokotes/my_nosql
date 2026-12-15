#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include <string.h>
#include "hashmap.h"

void hashmap_dump(Hash_Map *hm) {
  Bucket *bucket;
  Entry *entry;

  if (hm == NULL) {
    printf("hm_dump: no Hash_Map provided!\n");
    return;
  }

  printf("Hash_Map %p dump info:\n", (void *)hm);

  FOREACH_BUCKET(hm, bucket) {
    FOREACH_ENTRY(bucket, entry) {
      if (entry->has_child) {
        printf("  %s => *ptr to hashmap %p*\n", entry->key, (void*)entry->value.child);
        continue;
      }
      printf("  %s => %s\n", entry->key, entry->value.data);
    }
  }
}

#endif // DEBUG_H
