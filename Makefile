CC=cc
CFLAGS=-Wextra -Wall
STD=--std=c99
CORE_FILES=src/core/hash/murmur3.c src/core/hashmap.c src/core/hashmap_array.c
FS_FILES=src/fs/json.c
COMMON_FILES=src/common/string_view.c

main: src/main.c
	${CC} ${CFLAGS} ${STD} ${CORE_FILES} ${FS_FILES} ${COMMON_FILES} -ggdb src/main.c -o ./build/my_nosql 
