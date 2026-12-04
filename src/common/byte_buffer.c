#include <stdlib.h>
#include "byte_buffer.h"

int byte_buffer_init(Byte_Buffer *bb) {
	if (bb == NULL) return -1;

	bb->bytes = (char *)malloc(BYTE_BUF_MIN_CAP);
	bb->count = 0;
	bb->capacity = BYTE_BUF_MIN_CAP;

	return 0;
}

void byte_buffer_realloc(Byte_Buffer **bb, size_t new_size) {
	Byte_Buffer *ptr = *bb;

	*bb = realloc(ptr->bytes, new_size);
	memset(&ptr->bytes[ptr->count], 0, new_size - ptr->count);

	ptr->capacity = new_size;
}

void *byte_buffer_write(Byte_Buffer *bb, const void *data, size_t size) {
	size_t end = bb->count;

	if (bb == NULL || data == NULL || size == 0) return NULL;

	if (bb->capacity < end + size) {
		size_t d_cap = bb->capacity * 2;
		size_t new_size = d_cap > end + size ? d_cap : d_cap + size;
		// WILL NOT WORK!!!
		byte_buffer_realloc(&bb, new_size);
	}

	memcpy(&bb->bytes[end], data, size);
	bb->count += size;
	
	return &bb->bytes[end];
}

int byte_buffer_remove(Byte_Buffer *bb, void **data_ptr, size_t size) {
	// Checking if Byte_Buffer is empty or undefined, or data_ptr is undefined
	if (bb == NULL || bb->count == 0 || *data_ptr == NULL) return -1;

	memset(*data_ptr, 0, size);
	*data_ptr = NULL;
	
	return 0;
}

void byte_buffer_free(Byte_Buffer *bb) {
	free(bb->bytes);
}
