#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "server.h"

void server_init(Server *server) {
  
  server->sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (server->sockfd == -1) {
    printf("server_init: %s.\n", strerror(errno));
    exit(1);
  }

  memset(&server->address, 0, sizeof(struct sockaddr_in));

  server->address.sin_family = AF_INET;
  server->address.sin_port = htons(1234);
  server->address.sin_addr.s_addr = INADDR_ANY;
  
  if (bind(server->sockfd, (struct sockaddr*)&server->address, sizeof(server->address)) == -1) {
    printf("server_init: %s.\n", strerror(errno));
    exit(1);
  }
}

void server_listen(Server *server) {
  int new_socket;
  char buf[1024];
  socklen_t addrlen = sizeof(server->address);

  memset(buf, 0, 1024);

  if (listen(server->sockfd, 1) == -1) {
    printf("server_listen: %s.\n", strerror(errno));
    exit(1);
  }
  
  if ((new_socket = accept(server->sockfd, (struct sockaddr*)&server->address, &addrlen)) < 0) {
    printf("server_listen: %s.\n", strerror(errno));
    exit(1);
  }

  send(new_socket, "HELLO WORLD!\n", 13, 0);

  // Simple echo server;
  while(1) {
    memset(buf, 0, 1024);
    read(new_socket, buf, 1024 - 1);
    printf("%s", buf);

    send(new_socket, buf, 1024, 0);
  }

  if (close(new_socket) == -1) {
    printf("server_close: %s.\n", strerror(errno));
    exit(1);
  }
}

void server_close(Server *server) {
  if (close(server->sockfd) == -1) {
    printf("server_close: %s.\n", strerror(errno));
    exit(1);
  }
}
