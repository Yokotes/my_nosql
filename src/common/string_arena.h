#pragma once

#include <stddef.h>

#define STRING_ARENA_MIN_SIZE 512

// Allocated memory for strings;
typedef struct {
	char storage[STRING_ARENA_MIN_SIZE];
	size_t capacity;
	size_t count;
} String_Arena;

// Pointer to some allocated space that contains string in String_Arena;
typedef struct {
	char *data;
	size_t count;
} String_View;

void string_arena_realloc(String_Arena *sa);

int string_arena_write(String_Arena *sa, String_View *sv, const char *data, size_t len);

int string_arena_remove(String_View *sv);
