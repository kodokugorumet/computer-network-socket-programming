#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PATH "./sock_addr"

int main() {
    int sd, ns;
    int len;
    char buf[256];
    struct sockaddr_un addr, client;

    unlink(SOCKET_PATH);

    sd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    if (bind(sd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    len = sizeof(client);
    if((ns = accept(sd, (struct sockaddr *)&client, &len)) == -1) {
            perror("accept");
            exit(1);
    }
    
    while(1) {
        int recv_len = recv(ns, buf, sizeof(buf) - 1, 0);
        if (recv_len == -1) {
            perror("recv");
            exit(1);
        }

        buf[recv_len] = '\0';
        printf("%s\n", buf);
        
        if (strcmp(buf, "\\quit") == 0) {
            break;
        }
    }

    close(ns);
    close(sd);
    unlink(SOCKET_PATH);

    return 0;
}