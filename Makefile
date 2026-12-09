CC=gcc
CFLAGS=-Wextra -Wall -pedantic
STD=--std=c99
CORE_FILES=src/core/murmur3.c src/core/key_storage.c src/core/entry.c src/core/bucket.c src/core/hashmap.c 
COMMON_FILES=src/common/byte_buffer.c

main: src/main.c
	${CC} ${CFLAGS} ${STD} ${CORE_FILES} ${COMMON_FILES} -g src/main.c -o build/my_nosql
