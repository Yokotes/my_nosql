CC=gcc
CFLAGS=-Wextra -Wall -pedantic
STD=--std=c99
CORE_FILES=src/core/murmur3.c src/core/entry.c 

main: src/main.c
	${CC} ${CFLAGS} ${STD} src/main.c ${CORE_FILES} -o build/my_nosql
