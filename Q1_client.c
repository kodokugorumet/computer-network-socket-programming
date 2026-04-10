#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PATH "./sock_addr"

int main() {
    int sd;
    struct sockaddr_un server;
    char buf[256];

    sd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sun_family = AF_UNIX;
    strcpy(server.sun_path, SOCKET_PATH);

    if(connect(sd, (struct sockaddr *)&server, sizeof(server)) == -1) {
            perror("connect");
            exit(1);
    }
        
    while(1) {
        if(fgets(buf, sizeof(buf), stdin) == NULL)
            break;
        
        buf[strcspn(buf, "\n")] = '\0';
        
        if(send(sd, buf, strlen(buf) + 1, 0) == -1) {
            perror("send");
            exit(1);
        }
        if (strcmp(buf, "\\quit") == 0)
            break;
    }

    close(sd);
    return 0;
}