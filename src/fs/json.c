#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../common/string_view.h"
#include "../core/hashmap.h"
#include "../core/hashmap_array.h"

void json_write_hashmap(Hash_Map *, FILE *);
void json_parse_hashmap(char *, size_t *);

// PRIVATE THINGS
// TODO: Optimize whole PRIVATE SECTION;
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

void json_parse_array(char *data, size_t *pos) {
  bool is_parsing = false;
  String_View item = {0};

  while(data[*pos] != ']') {
    switch(data[*pos]) {
      case '\"':
        (*pos)++;
        
        // Simple state machine;
        if (!is_parsing) {
          item.data = data + *pos;
          is_parsing = true;
        } else if (is_parsing) {
          is_parsing = false;

          printf(SV_Format",", SV_Args(item));

          memset(&item, 0, sizeof(item));
        }
        
        break;
      case '{':
        (*pos)++;

        json_parse_hashmap(data, pos);
        
        printf("Hashmap,");

        memset(&item, 0, sizeof(item));

        break;
      default:
        if (is_parsing) item.count++;
        
        (*pos)++;
    }
  }

  (*pos)++;
}

void json_parse_hashmap(char *data, size_t *pos) {
  bool key_parsed = false, is_parsing = false;
  String_View key = {0}, value = {0};

  while(data[*pos] != '}') {
    switch(data[*pos]) {
      case '\"':
        (*pos)++;
        
        // Simple state machine;
        if (!key_parsed && !is_parsing) { // Starting key parsing;
          key.data = data + *pos;
          is_parsing = true;
        } else if (!key_parsed && is_parsing) { // Ending key parsing;
          is_parsing = false;
          key_parsed = true;
        } else if (key_parsed && !is_parsing) { // Starting value parsing;
          value.data = data + *pos;
          is_parsing = true;
        } else if (key_parsed && is_parsing) { // Ending value parsing;
          is_parsing = false;

          printf(SV_Format":", SV_Args(key));
          printf(SV_Format"\n", SV_Args(value));

          key_parsed = false;

          memset(&key, 0, sizeof(key));
          memset(&value, 0, sizeof(value));
        }

        break;
      case '{':
        (*pos)++;

        json_parse_hashmap(data, pos);
        
        printf(SV_Format":", SV_Args(key));
        printf("Hashmap\n");

        key_parsed = false;
        memset(&key, 0, sizeof(key));

        break;
      case '[':
        (*pos)++;

        json_parse_array(data, pos);

        printf(SV_Format":", SV_Args(key));
        printf("Array\n");

        key_parsed = false;
        memset(&key, 0, sizeof(key));

        break;
      default:
        if (!key_parsed && is_parsing) key.count++;
        else if (key_parsed && is_parsing) value.count++;
        
        (*pos)++;
        break;
    }
  }
  
  (*pos)++;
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


void json_read_root(Hash_Map *root) {
  char *buf = NULL;
  size_t content_size, pos = 1;
  
  (void) root;
  
  buf = read_file_to_buffer(&content_size);

  printf("%s\n", buf);

  json_parse_hashmap(buf, &pos);

  free(buf);
}
