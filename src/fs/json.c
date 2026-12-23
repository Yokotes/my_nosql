#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../core/hashmap.h"
#include "../core/hashmap_array.h"

void json_write_hashmap(Hash_Map *, FILE *);
void json_parse_hashmap(Hash_Map *, char *, size_t *);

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

void json_parse_array(Hash_Map *hm, char *data, size_t *pos) {
  bool is_parsing = false;
  char item[VALUE_SIZE], *ptr;
  size_t parsed = 0;
  Hash_Map *child;

  memset(item, 0, VALUE_SIZE * sizeof(char));

  while(data[*pos] != ']') {
    switch(data[*pos]) {
      case '\"':
        (*pos)++;
        
        // Simple state machine;
        if (!is_parsing) {
          ptr = data + *pos;
          is_parsing = true;
        } else if (is_parsing) {
          strncpy(item, ptr, parsed);
          hashmap_array_push_value(hm, item);

          is_parsing = false;
          parsed = 0;
          memset(item, 0, VALUE_SIZE * sizeof(char));
        }
        
        break;
      case '{':
        (*pos)++;

        child = malloc(sizeof(Hash_Map));
        hashmap_init(child);

        json_parse_hashmap(child, data, pos);
        hashmap_array_push_child(hm, child);

        break;
      default:
        if (is_parsing) parsed++;
        
        (*pos)++;
    }
  }

  (*pos)++;
}

void json_parse_hashmap(Hash_Map *hm, char *data, size_t *pos) {
  bool key_parsed = false, is_parsing = false;
  char key[KEY_SIZE], value[VALUE_SIZE], *ptr;
  size_t parsed = 0;
  Hash_Map *child;

  memset(key, 0, KEY_SIZE * sizeof(char));
  memset(value, 0, VALUE_SIZE * sizeof(char));

  while(data[*pos] != '}') {
    switch(data[*pos]) {
      case '\"':
        (*pos)++;
        
        // Simple state machine;
        if (!key_parsed && !is_parsing) { // Starting key parsing;
          ptr = data + *pos;
          is_parsing = true;
        } else if (!key_parsed && is_parsing) { // Ending key parsing;
          strncpy(key, ptr, parsed);

          parsed = 0;
          is_parsing = false;
          key_parsed = true;
        } else if (key_parsed && !is_parsing) { // Starting value parsing;
          ptr = data + *pos;
          is_parsing = true;
        } else if (key_parsed && is_parsing) { // Ending value parsing;
          strncpy(value, ptr, parsed);
          hashmap_set_value(hm, key, value);

          is_parsing = false;
          key_parsed = false;
          parsed = 0;

          memset(key, 0, KEY_SIZE * sizeof(char));
          memset(value, 0, VALUE_SIZE * sizeof(char));
        }
        break;
      case '{':
        (*pos)++;

        child = malloc(sizeof(Hash_Map));
        hashmap_init(child);

        json_parse_hashmap(child, data, pos);
        hashmap_set_child(hm, key, child);

        memset(key, 0, KEY_SIZE * sizeof(char));

        break;
      case '[':
        (*pos)++;

        child = malloc(sizeof(Hash_Map));
        hashmap_init(child);
        hashmap_array_init(child);

        json_parse_array(child, data, pos);
        hashmap_set_child(hm, key, child);

        memset(key, 0, KEY_SIZE * sizeof(char));

        break;
      default:
        if (is_parsing) parsed++;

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
  
  buf = read_file_to_buffer(&content_size);
  printf("%s\n", buf);

  json_parse_hashmap(root, buf, &pos);

  free(buf);
}
