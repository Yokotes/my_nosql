#include <string.h>
#include <stdio.h>
#include "murmur3.h"
#include "entry.h"

EntryHashTable entry_table = {0};

// Private functions
EntryBucket *find_bucket(const char *key) {
	char buf[128] = {0};	
	unsigned int index;

	MurmurHash3_x64_128(key, strlen(key), DEF_SEED, buf);
	index = (unsigned int)(*buf) % TABLE_CAPACITY;

	return &entry_table.buckets[index];
}

Entry *bucket_find_entry(EntryBucket *bucket, const char *key) {
	for(unsigned int i = 0; i < bucket->count; i++) {
		if (strcmp(bucket->entries[i].key, key) == 0) return &bucket->entries[i];
	}

	return NULL;
}

int bucket_insert(EntryBucket *bucket, const char *key, const void *data, DataType data_type) {
	if (bucket->count == BUCKET_CAPACITY) return -1;

	// "Entry already exists" case
	Entry *entry;
	if ((entry = bucket_find_entry(bucket, key)) != NULL) {
		entry->data = data;
		entry->data_type = data_type;

		return 0;
	}
	
	// "New entry" case
	bucket->entries[bucket->count].key = key;
	bucket->entries[bucket->count].data = data;
	bucket->entries[bucket->count].data_type = data_type;

	bucket->count++;

	return 0;
}

// Publuc API
int entry_table_set(const char *key, const void *data, DataType data_type) {
	EntryBucket *bucket = find_bucket(key);	

	return bucket_insert(bucket, key, data, data_type);
}
 
Entry *entry_table_get(const char *key) {	
	EntryBucket *bucket = find_bucket(key);	

	return bucket_find_entry(bucket, key);
}

void entry_table_dump() {
	for (unsigned int i = 0; i < TABLE_CAPACITY; i++) {
		EntryBucket *bucket = &entry_table.buckets[i];

		if (bucket->count == 0) continue;

		printf("Bucket %d: [", i);
 
		for (unsigned int j = 0; j < bucket->count; j++) {
			printf("%s, ", bucket->entries[j].key);
		}

		printf("]\n");
	}
}
