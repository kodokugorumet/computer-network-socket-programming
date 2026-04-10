#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SOCKET_PORT 1557

int main() {
    int sd, ns;
    int len;
    char buf[256];
    struct sockaddr_in server, client;

    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(SOCKET_PORT);

    if (bind(sd, (struct sockaddr *)&server, sizeof(server)) == -1) {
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
        if (recv_len == -1 || recv_len == 0) {
            perror("recv");
            exit(1);
        }

        buf[recv_len] = '\0';
        printf("[YOU] %s\n", buf);

        if (strcmp(buf, "\\quit") == 0) {
            break;
        }

        if(fgets(buf, sizeof(buf), stdin) == NULL)
            break;
        
        buf[strcspn(buf, "\n")] = '\0';
        
        if(send(ns, buf, strlen(buf) + 1, 0) == -1) {
            perror("send");
            exit(1);
        }
        if (strcmp(buf, "\\quit") == 0)
            break;
    }

    close(ns);
    close(sd); 

    return 0;
}