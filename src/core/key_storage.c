#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "key_storage.h"

void key_storage_init(Key_Storage *ks) {
  if ((ks->data = malloc(KEY_STORAGE_CAP)) == NULL) {
    printf("key_storage_init: Cannot allocate memory!\n");
    exit(1);
  }
  ks->capacity = KEY_STORAGE_CAP;
  ks->used = 0;
}

void key_storage_free(Key_Storage *ks) {
  free(ks->data);

  ks->data = NULL;
  ks->used = 0;
  ks->capacity = 0;
}

int key_storage_realloc(Key_Storage *ks, size_t new_cap) {
  if (ks == NULL || ks-> data == NULL) return -1;

  char *new_ptr = realloc(ks->data, new_cap);

  if (new_ptr == NULL) return -1;
  
  ks->data = new_ptr;
  ks->capacity = new_cap;

  return 0;
}

char *key_storage_write(Key_Storage *ks, const char *key) {
  size_t len = strlen(key) + 1;
  size_t cap = ks->capacity;
  char *new_key_ptr;

  if (ks->used + len > cap) {
    size_t new_cap = cap * 2 > ks->used + len ? cap * 2 : cap * 2 + len;
  
    if (key_storage_realloc(ks, new_cap) == -1) {
      printf("key_storage_write: Cannot realloc memory for Key_Storage!\n");
      exit(1);
    } 
  }

  new_key_ptr = strncpy(&ks->data[ks->used], key, len);
  ks->used += len;

  return new_key_ptr;
}

void key_storage_remove(Key_Storage *ks, char *key) {
  size_t len = strlen(key) + 1;
  size_t new_used = ks->used - len;
  size_t zeros = ks->capacity - new_used;  

  strncpy(key, key + len, new_used);
  memset(&ks->data[new_used], 0, zeros);

  ks->used = new_used;
}
