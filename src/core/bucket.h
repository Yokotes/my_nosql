#pragma once

#include "key_storage.h"
#include "entry.h"

#define BUCKET_SIZE 5

typedef struct {
  Entry entries[BUCKET_SIZE];
  Key_Storage key_storage;
  size_t count;
} Bucket;

void bucket_set_entry(Bucket *, const char *, Entry);

void bucket_remove_entry_at(Bucket *, size_t);
