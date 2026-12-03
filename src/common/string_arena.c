#include <string.h>
#include <stdlib.h>
#include "string_arena.h"

void string_arena_realloc(String_Arena *sa) {
	realloc(sa, sa->capacity * 2);
	
	if (sa == NULL) return exit(1);

	sa->capacity *= 2;
	memcpy(sa->storage[sa->count], 0, sa->capacity);
}

int string_arena_write(String_Arena *sa, String_View *sv, const char *data, size_t len) {
	size_t end = sa->count;

	if (end + len < sa->capacity) {
		memcpy(sa->storage[end], data, len);
		sv->data = sa->storage[end];
		sv->count = len;
		return 0;
	}
}
