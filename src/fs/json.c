#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../core/hashmap.h"
#include "../core/hashmap_array.h"

void json_write_hashmap(Hash_Map *, FILE *);

// PRIVATE THINGS
void json_write_array(Hash_Map *hm, FILE *file) {
  Entry entry;

  fputc('[', file);

  for (size_t i = 0; i < hm->stored; i++) {
    entry = hashmap_array_at(hm, i);
    
    if (entry.has_child)
      json_write_hashmap(entry.value.child, file);
    else
      fprintf(file, "\"%s\"", entry.value.data);
    
    if (i != hm->stored - 1)
      fputc(',', file);
  }

  fputc(']', file);
}

void json_write_hashmap(Hash_Map *hm, FILE *file) {
  Bucket *bucket;
  Entry *entry;
  int index = -1;

  fputc('{', file);

  FOREACH_BUCKET(hm, bucket) {
    FOREACH_ENTRY(bucket, entry) {
      index++;
      fprintf(file, "\"%s\" : ", entry->key);
      
      if (entry->has_child) {
        if (entry->value.child->is_array)
          json_write_array(entry->value.child, file);
        else 
          json_write_hashmap(entry->value.child, file);
      }
      else 
        fprintf(file, "\"%s\"", entry->value.data);

      if ((size_t)index != hm->stored - 1)
        fputc(',', file); 
    }
  }

  fputc('}', file);
}

// PUBLIC API
void json_write_root(Hash_Map *root) {
  FILE *data_file = fopen("./data.json", "w");
  
  if (data_file == NULL) {
    printf("json_write: %s\n", strerror(errno));
    exit(1);
  }
  
  json_write_hashmap(root, data_file);

  fclose(data_file);
}

// TODO: Complete read function;
void json_read_root(Hash_Map *root) {
  FILE *data_file = fopen("./data.json", "r");
  unsigned char ch;
  bool is_key, is_value;
  
  if (data_file == NULL) {
    printf("json_write: %s\n", strerror(errno));
    exit(1);
  }

  while((ch = fgetc(data_file)) != EOF) {
    if (ch == NULL) {
      printf("json_read_root: %s\n", strerror(errno));
      exit(1);
    }
  }

  fclose(data_file);
}
