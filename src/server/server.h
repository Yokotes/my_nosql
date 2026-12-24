#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>

typedef struct {
  int sockfd;
  struct sockaddr_in address;
} Server;

void server_init(Server *);

void server_listen(Server *);

void server_close(Server *);

#endif // SERVER_H
