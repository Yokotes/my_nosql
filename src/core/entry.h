#pragma once
#include <stddef.h>

#define TABLE_CAPACITY 10000
#define BUCKET_CAPACITY 10
#define DEF_SEED 1

typedef struct {
	const char *key;
	const void *data; 
	size_t size;
} Entry;

typedef struct {
	Entry entries[BUCKET_CAPACITY];
	unsigned int count;
} EntryBucket;

typedef struct {
	EntryBucket buckets[TABLE_CAPACITY];
	unsigned int count;
} EntryHashTable;

// Private functions
unsigned int get_table_index(const char *key);

int bucket_insert(EntryBucket *bucket, const char *key, const void *data, size_t size);

Entry *bucket_find_entry(EntryBucket *bucket, const char *key);

// Public API
int entry_table_set(const char *key, const void *data, size_t size);

Entry *entry_table_get(const char *key);

int entry_table_remove(const char *key);
