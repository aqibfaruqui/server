#ifndef __SERVER__
#define __SERVER__

#include <stdbool.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <string.h>

#define MAX_LINE 8192

void handle_request(int fd);
int open_listenfd(char* port);

#endif /* __SERVER__ */