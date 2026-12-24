#include <stdio.h>
#include "core/hashmap.h"
#include "core/hashmap_array.h"
#include "fs/json.h"
#include "server/server.h"

int main(void) {
  Hash_Map hm;
  Server server;

  hashmap_init(&hm);

  json_read_root(&hm);

  server_init(&server);

  server_listen(&server);

  server_close(&server);

  hashmap_free(&hm);

  return 0;
} 
