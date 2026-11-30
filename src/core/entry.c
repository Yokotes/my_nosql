#include <string.h>
#include "entry.h"
#include "murmur3.h"

EntryHashTable entry_table = {0};

// Private functions
unsigned int get_table_index(const char *key) {
	char buf[128];	

	MurmurHash3_x64_128(key, strlen(key), DEF_SEED, buf);

	return (int)(*buf) % TABLE_CAPACITY;
}

int bucket_insert(EntryBucket *bucket, const char *key, const void *data, size_t size) {
	if (bucket->count == BUCKET_CAPACITY) return -1;

	bucket->entries[bucket->count].key = key;
	bucket->entries[bucket->count].data = data;
	bucket->entries[bucket->count].size = size;

	bucket->count++;

	return 0;
}

Entry *bucket_find_entry(EntryBucket *bucket, const char *key) {
	for(unsigned int i = 0; i < bucket->count; i++) {
		if (strcmp(bucket->entries[i].key, key) == 0) return &bucket->entries[i];
	}

	return NULL;
}

// Publuc API
int entry_table_set(const char *key, const void *data, size_t size) {
	unsigned int index = get_table_index(key);
	EntryBucket *bucket = &entry_table.buckets[index];

	return bucket_insert(bucket, key, data, size);
}
 
Entry *entry_table_get(const char *key) {	
	unsigned int index = get_table_index(key);
	EntryBucket *bucket = &entry_table.buckets[index];

	return bucket_find_entry(bucket, key);
}
