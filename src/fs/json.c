#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "../core/hashmap.h"

// TODO: Add implementation for hashmap array, now it will be working but as simple hashmap;
void json_write_hashmap(Hash_Map *hm, FILE *file) {
  Bucket *bucket;
  Entry *entry;
  int index = -1;

  // Writing open bracket in the begining;
  fputc('{', file);

  // Writing hashmap content;
  FOREACH_BUCKET(hm, bucket) {
    FOREACH_ENTRY(bucket, entry) {
      index++;

      if (entry->has_child) {
        fprintf(file, "\"%s\" : ", entry->key);
        json_write_hashmap(entry->value.child, file);

        if ((size_t)index != hm->stored - 1) fputc(',', file); // If elem isnt last put leading comma after it;

        continue;
      }

      fprintf(file, "\"%s\" : \"%s\"", entry->key, entry->value.data);

      if ((size_t)index != hm->stored - 1) fputc(',', file); // If elem isnt last put leading comma after it;
    }
  }

  // Writing close bracket in the end;
  fputc('}', file);
}

void json_write_root(Hash_Map *root) {
  FILE *data_file = fopen("./data.json", "w");
  
  if (data_file == NULL) {
    printf("json_write: Error %d\n", errno);
    exit(1);
  }
  
  json_write_hashmap(root, data_file);

  fclose(data_file);
}
