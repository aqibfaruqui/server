/*
 * A simple, iterative HTTP/1.0 web server that uses
 * GET to serve static and dynamic content
 */

#include "server.h"

int open_listenfd(char* port) {

}

void handle_request(int fd) {
    
}

int main(int argc, char **argv){
    if (argc != 2) {
        fprintf(STDERR_FILENO, "usage: %s <port>\n", argv[0]);
        exit(1);
    }

    int connectfd, listenfd;
    char hostname[MAX_LINE], port[MAX_LINE];
    socklen_t clientlen;
    struct sockaddr_storage clientaddr;

    // Open a server-side listening socket
    listenfd = open_listenfd(argv[1]);

    while (true) {
        // Accept client-side connection request
        clientlen = sizeof(clientaddr);
        connectfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);   
        
        // Convert socket address to host and service names
        getnameinfo((struct sockaddr *) &clientaddr, clientlen,
                    hostname, MAX_LINE, 
                    port, MAX_LINE, 0);

        // Perform HTTP transaction
        handle_request(connectfd);
        close(connectfd);
    }
}