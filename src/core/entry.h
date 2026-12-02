#pragma once

#define TABLE_CAPACITY 10000
#define BUCKET_CAPACITY 10
#define DEF_SEED 1

typedef enum {
	T_NUMBER,
	T_STRING,
} DataType;

typedef struct {
	const char *key;
	const void *data; 
	DataType data_type;
} Entry;

typedef struct {
	Entry entries[BUCKET_CAPACITY];
	unsigned int count;
} EntryBucket;

typedef struct {
	EntryBucket buckets[TABLE_CAPACITY];
} EntryHashTable;

int entry_table_set(const char *key, const void *data, DataType data_type);

Entry *entry_table_get(const char *key);

int entry_table_remove(const char *key);

void entry_table_dump();
