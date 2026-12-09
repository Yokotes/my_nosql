#include "bucket.h"
#include "entry.h"

void bucket_set_entry(Bucket *b, const char *key, Entry entry) {
  entry.key = key_storage_write(&b->key_storage, key);
  b->entries[b->count] = entry;
  
  b->count++;
}

void bucket_remove_entry_at(Bucket *b, size_t index) {
  // Remove entry by shifting others
  for (size_t i = index; i < b->count; i++) {
    Entry next = {0};

    if (i+1 < b->count) next = b->entries[i+1];

    b->entries[i] = next;
  }
  // Removing key from key_storage: TODO
  b->count--;
}
