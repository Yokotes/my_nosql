CC=gcc
CFLAGS=-Wextra -Wall -pedantic
STD=--std=c99
CORE_FILES=src/core/murmur3.c src/core/key_storage.c src/core/data_storage.c src/core/hm_index.c src/core/hm.c 

main: src/main.c
	${CC} ${CFLAGS} ${STD} ${CORE_FILES} ${COMMON_FILES} src/main.c -o build/my_nosql
