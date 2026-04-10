#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PORT 1557
#define SERVER_IP "127.0.0.1"

int main() {
    int sd;
    struct sockaddr_in server;
    char buf[256];

    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(SERVER_IP);
    server.sin_port = htons(SOCKET_PORT);
 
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

        int recv_len = recv(sd, buf, sizeof(buf) - 1, 0);
        if (recv_len == -1 || recv_len == 0) {
            perror("recv");
            exit(1);
        }

        buf[recv_len] = '\0';
        printf("[YOU] %s\n", buf);

        if (strcmp(buf, "\\quit") == 0) {
            break;
        }
    }

    close(sd);
    return 0;
}