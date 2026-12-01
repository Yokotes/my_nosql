#include <string.h>
#include <stdio.h>
#include "murmur3.h"
#include "entry.h"

EntryHashTable entry_table = {0};

// Private functions
EntryBucket *find_bucket(const char *key) {
	char buf[128];	

	MurmurHash3_x64_128(key, strlen(key), DEF_SEED, buf);

	return &entry_table.buckets[(int)(*buf) % TABLE_CAPACITY];
}

Entry *bucket_find_entry(EntryBucket *bucket, const char *key) {
	for(unsigned int i = 0; i < bucket->count; i++) {
		if (strcmp(bucket->entries[i].key, key) == 0) return &bucket->entries[i];
	}

	return NULL;
}

int bucket_insert(EntryBucket *bucket, const char *key, const void *data, size_t size) {
	if (bucket->count == BUCKET_CAPACITY) return -1;

	// "Entry already exists" case
	Entry *entry;
	if ((entry = bucket_find_entry(bucket, key)) != NULL) {
		entry->data = data;
		entry->size = size;

		return 0;
	}
	
	// "New entry" case
	bucket->entries[bucket->count].key = key;
	bucket->entries[bucket->count].data = data;
	bucket->entries[bucket->count].size = size;

	bucket->count++;

	return 0;
}

// Publuc API
int entry_table_set(const char *key, const void *data, size_t size) {
	EntryBucket *bucket = find_bucket(key);	

	return bucket_insert(bucket, key, data, size);
}
 
Entry *entry_table_get(const char *key) {	
	EntryBucket *bucket = find_bucket(key);	

	return bucket_find_entry(bucket, key);
}

void entry_table_dump() {
	for (unsigned int row = 0; row < TABLE_CAPACITY; row++) {
		printf("Row: %d, Buckets: [", row);
		
		for (unsigned int col = 0; col < entry_table.buckets[row].count; col++) {
			printf("%s, ", entry_table.buckets[row].entries[col].key);
		}
		
		printf("]\n");
	}
}
