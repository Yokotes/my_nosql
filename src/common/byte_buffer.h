#pragma once

#include <string.h>

#define BYTE_BUF_MIN_CAP 1024

typedef struct {
	char *bytes;
	size_t capacity;
	size_t count;
} Byte_Buffer;

int byte_buffer_init(Byte_Buffer *bb);

void *byte_buffer_write(Byte_Buffer *bb, const void *data, size_t size);

int byte_buffer_remove(Byte_Buffer *bb, void **data_ptr, size_t size);

void byte_buffer_free(Byte_Buffer *bb);
