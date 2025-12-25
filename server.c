/*
 * A simple, iterative HTTP/1.0 web server that uses
 * GET to serve static and dynamic content
 */

#include "server.h"

#define LISTENQ 0   // TODO: Fix stub for LISTENQ flag that I cannot find

int open_listenfd(char* port) {
    struct addrinfo hints, *result, *p;
    int listenfd, optval = 1;

    /* Get list of potential server addresses */
    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_socktype = SOCK_STREAM;                // Accept connections
    hints.ai_flags = AI_PASSIVE | AI_ADDRCONFIG;    // ... on any IP address
    hints.ai_flags |= AI_NUMERICSERV;               // ... using any port number
    getaddrinfo(NULL, port, &hints, &result);

    /* Walk result list of server addresses for one that successfully binds */
    for (p = result; p; p = p->ai_next) {

        /* Create socket descriptor */
        if ((listenfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) < 0)
            continue;   // Socket failed, continue trying

        /* 
         * Configure server to immediately begin accepting connect() requests 
         * - Default for a restarted server is to deny requests for ~30 seconds
         * - Eliminates "Address already in use" error from bind()
         */
        setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, 
                  (const void *)&optval, sizeof(int));

        /* Bind socket descriptor to server address */
        if (bind(listenfd, p->ai_addr, p->ai_addrlen) == 0)
            break;      // Socket succeeded :D
        
        close(listenfd);
    }

    /* Clean up */
    freeaddrinfo(result);
    if (!p) return -1;  // No address worked

    /* Let socket listen for connection requests */
    if (listen(listenfd, LISTENQ) < 0) {
        close(listenfd);
        return -1;
    }

    return listenfd;
}

void handle_request(int fd) {
    // bool is_static;
    // struct stat sbuf;
}

int main(int argc, char **argv){
    if (argc != 2) {
        fprintf(STDERR_FILENO, "usage: %s <port>\n", argv[0]);
        exit(1);
    }

    int rc, connectfd, listenfd;
    char hostname[MAX_LINE], port[MAX_LINE];
    socklen_t clientlen;
    struct sockaddr_storage clientaddr;

    /* Open a server-side listening socket */
    listenfd = open_listenfd(argv[1]);

    while (true) {
        /* Accept client-side connection request */
        clientlen = sizeof(clientaddr);
        connectfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientlen);   
        
        /* Convert socket address to host and service names */
        if ((rc = getnameinfo((struct sockaddr *) &clientaddr, clientlen,
            hostname, MAX_LINE, port, MAX_LINE, 0)) != 0) {
            fprintf(STDERR_FILENO, "getnameinfo() error: %s\n", gai_strerror(rc));
            exit(1);
        }

        /* Perform HTTP transaction */
        handle_request(connectfd);
        close(connectfd);
    }
}