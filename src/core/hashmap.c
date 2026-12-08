#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "murmur3.h"
#include "hashmap.h"
#include "entry.h"

#define CALC_LOAD_FACTOR(stored, cap) (((double)stored) / ((cap) * BUCKET_SIZE))

unsigned int find_index(const char *key, size_t cap) {
	char buf[128];

	MurmurHash3_x64_128(key, strlen(key), SEED, &buf);

	return (unsigned int)(*buf) % cap;
}

Bucket *bucket_find(Hash_Map *hm, const char *key) {
	return &hm->buckets[find_index(key, hm->capacity)];
}

void hash_map_init(Hash_Map *hm) {
	// Init buckets
	if ((hm->buckets = malloc(HASH_MAP_MIN_SIZE * sizeof(Bucket))) == NULL) {
		printf("hash_map_init: Cannot allocate memory for hashmap!\n");
		exit(1);
	}	
	hm->capacity = HASH_MAP_MIN_SIZE;
	hm->stored = 0;
	hm->load_factor = 0;

	// Init key storage
	key_storage_init(&hm->key_storage);
}

void hash_map_resize(Hash_Map *hm) {
	size_t new_cap = hm->capacity * 2;
	Bucket *old_b, *new_b, *new_buckets = malloc(new_cap * sizeof(Bucket));
	Entry *entry;	

	if (new_buckets == NULL) {
		printf("hash_map_resize: Cannot allocate memory!\n");
		exit(1);
	}
	
	for (size_t i = 0; i < hm->capacity; i++) {
		old_b = &hm->buckets[i];

		for (size_t j = 0; j < old_b->count; j++) {
			entry = &old_b->entries[j];
			
			new_b = &new_buckets[find_index(entry->key, new_cap)];
			new_b->entries[new_b->count++] = *entry;
		}
	}

	free(hm->buckets);
	hm->buckets = new_buckets;
	hm->capacity = new_cap;
	hm->load_factor = CALC_LOAD_FACTOR(hm->stored, hm->capacity); 
}

Entry *hash_map_get(Hash_Map *hm, const char *key) {
	Bucket *b = bucket_find(hm, key);
	Entry *entry;
	
	for (size_t i = 0; i < b->count; i++) {
		entry = &(b->entries[i]);
		
		if (strcmp(entry->key, key) == 0) return entry;
	}

	return NULL;
}

void hash_map_set(Hash_Map *hm, const char* key, const void *data, Value_Type type) {
	Bucket *b;
	Entry *entry = hash_map_get(hm, key);
	
	// Setting entry
	if (entry == NULL) {
		b = bucket_find(hm, key);
		entry = &b->entries[b->count++];
		entry->key = key_storage_write(&hm->key_storage, key);
		
		hm->stored++;
		hm->load_factor = CALC_LOAD_FACTOR(hm->stored, hm->capacity);
	}
	
	entry_set(entry, data, type);

	// If load_factor is large or bucket is full, resize hashmap
	if (hm->load_factor > 0.7 || b->count == BUCKET_SIZE) hash_map_resize(hm);
}

void hash_map_destroy(Hash_Map *hm) {
	key_storage_free(&hm->key_storage);
	free(hm->buckets);
}

void hash_map_dump(Hash_Map *hm) {
	Bucket *b;

	printf("Hash_Map dump:\n");
	printf("  Key_Storage: %lu used of %lu\n", hm->key_storage.used, hm->key_storage.capacity);
	printf("  Capacity: %lu\n", hm->capacity);
	printf("  Stored: %lu\n", hm->stored);
	printf("  Load factor: %.2f\n", hm->load_factor);
	printf("  Entries:\n");

	for (size_t i = 0; i < hm->capacity; i++) {
		b = &hm->buckets[i];

		for (size_t j = 0; j < b->count; j++) {
			printf("    ");
			entry_dump(b->entries[j]);
		}
	}
}
