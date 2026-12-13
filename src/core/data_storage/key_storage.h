#ifndef KEY_STORAGE_H
#define  KEY_STORAGE_H

#include <stddef.h>

#define KEY_STORAGE_CAP 64

typedef struct {
  char *data;
  size_t used;
  size_t capacity;
} Key_Storage;

void ks_init(Key_Storage *);

char *ks_write(Key_Storage *, const char *);

void ks_free(Key_Storage *);

#endif // KEY_STORAGE_H
