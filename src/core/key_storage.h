#pragma once

#include <stddef.h>

#define KEY_STORAGE_CAP 64

typedef struct {
  char *data;
  size_t used;
  size_t capacity;
} Key_Storage;

void key_storage_init(Key_Storage *);

char *key_storage_write(Key_Storage *, const char *);

void key_storage_free(Key_Storage *);
