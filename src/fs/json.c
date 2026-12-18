#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../common/string_view.h"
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
char *read_file_to_buffer(size_t *content_size) {
  FILE *file = fopen("./data.json", "r");
  char *buf;
  long file_size;
  
  if (file == NULL) {
    printf("read_file_to_buffer: %s\n", strerror(errno));
    exit(1);
  }

  fseek(file, 0, SEEK_END);
  file_size = ftell(file);
  *content_size = file_size;
  fseek(file, 0, SEEK_SET);

  if (file_size == -1) {
    printf("read_file_to_buffer: %s\n", strerror(errno));
    exit(1);
  } 

  buf = malloc(sizeof(char) * file_size);
  
  if (buf == NULL) {
    printf("read_file_to_buffer: cannot allocate memory for buffer!\n");
    exit(1);
  }

  if (fread(buf, 1, *content_size, file) != *content_size) {
    printf("read_file_to_buffer: cannot read whole data file!\n");
    exit(1);
  }

  fclose(file);

  return buf;
}

void json_read_root(Hash_Map *root) {
  char *buf = NULL;
  size_t content_size;
  String_View content = {0};
  bool is_key_parsed = false, is_value_parsed = true, is_inside_hashmap = false, is_inside_array = false;
  
  (void) root;
  
  buf = read_file_to_buffer(&content_size);
  content.data = buf;
  content.count = content_size;
  printf(SV_Format"\n", SV_Args(content));

  // Starting from 1 to skip first '{';
  // TODO: Working not well;
  for (size_t i = 1; i < content.count; i++) {
    String_View src = { .data = content.data + i + 1, .count = content.count - i - 1};

    if (content.data[i] == '\"' && !is_inside_hashmap && !is_inside_array) {
      // Key case;
      if (!is_key_parsed && is_value_parsed) {
        String_View key = string_view_chop_until(src, '\"');

        is_key_parsed = true;
        is_value_parsed = false;
        i += key.count + 1;

        printf(SV_Format": ", SV_Args(key));
        continue;
      }
      // Value case;
      if (!is_value_parsed) {
        String_View str_value = string_view_chop_until(src, '\"');

        is_value_parsed = true;
        is_key_parsed = false;
        i += str_value.count + 1;

        printf(SV_Format"\n", SV_Args(str_value));
        continue;
      }
    } else if (content.data[i] == '{') is_inside_hashmap = true;
      else if (content.data[i] == '}') is_inside_hashmap = false;
      else if (content.data[i] == '[') is_inside_array = true;
      else if (content.data[i] == ']') is_inside_array = false;
  }

  free(buf);
}
