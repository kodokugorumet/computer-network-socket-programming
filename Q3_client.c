#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOCKET_PORT 1557
#define SERVER_IP "127.0.0.1"
#define BUF_SIZE 1024

void get_message(int *ns, char *buf, int bufsz) {
    int recv_len = recv(*ns, buf, bufsz - 1, 0);
    if (recv_len == -1 || recv_len == 0) {
        perror("recv");
        exit(1);
    }
    buf[recv_len] = '\0';
}

void send_message(int *ns, char *buf) {
    if(send(*ns, buf, strlen(buf) + 1, 0) == -1) {
        perror("send");
        exit(1);
    }
}

void get_input(char *buf, int bufsz) {
    if(fgets(buf, bufsz, stdin) == NULL)
        return;
        
    buf[strcspn(buf, "\n")] = '\0';
}

void recv_file(int *sd) {
    char buf[BUF_SIZE];
    char recv_filename[256];
    char save_filename[256];
    int name_len;
    int file_size;
    int read_cnt;
    int total_received = 0;
    
    if (recv(*sd, &name_len, sizeof(name_len), 0) <= 0) {
        perror("Name length recv error");
        return;
    }
    name_len = ntohl(name_len);

    int received_name_len = 0;
    while(received_name_len < name_len) {
        int r = recv(*sd, recv_filename + received_name_len, name_len - received_name_len, 0);
        if (r <= 0) break;
        received_name_len += r;
    }
    recv_filename[name_len] = '\0';

    strcpy(save_filename, recv_filename);

    if (recv(*sd, &file_size, sizeof(file_size), 0) <= 0) {
        perror("File size recv error");
        return;
    }
    file_size = ntohl(file_size);

    FILE *fp = fopen(save_filename, "wb");
    if (fp == NULL) {
        perror("File open error");
        return;
    }

    while (total_received < file_size) {
        int remain = file_size - total_received;
        int request_len = (remain < BUF_SIZE) ? remain : BUF_SIZE;

        read_cnt = recv(*sd, buf, request_len, 0);
        if (read_cnt <= 0) break;

        fwrite(buf, 1, read_cnt, fp);
        total_received += read_cnt;
    }
    
    fclose(fp);
}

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
 
    if (connect(sd, (struct sockaddr *)&server, sizeof(server)) == -1) {
            perror("connect");
            exit(1);
    }
     
    while(1) {
        get_message(&sd, buf, sizeof(buf));
        printf("%s", buf);

        get_input(buf, sizeof(buf));

        if (strcmp(buf, "1") == 0) {
            strcpy(buf, "\\service 1");
            send_message(&sd, buf);
            get_message(&sd, buf, sizeof(buf));
            printf("%s", buf);
        }
        else if (strcmp(buf, "2") == 0) {
            strcpy(buf, "\\service 2");
            send_message(&sd, buf);
            get_message(&sd, buf, sizeof(buf));
            printf("%s", buf);
            get_input(buf, sizeof(buf));
            send_message(&sd, buf);
            if (strcmp(buf, "1") == 0 || strcmp(buf, "2") == 0) {
                recv_file(&sd);
            }
        }
        else if (strcmp(buf, "3") == 0) {
            strcpy(buf, "\\service 3");
            send_message(&sd, buf);
            while (1) {
                get_input(buf, sizeof(buf));
                send_message(&sd, buf);
                get_message(&sd, buf, sizeof(buf));
                printf("[You] %s\n", buf);
                if (strcmp(buf, "\\quit") == 0) {
                    break;
                }
            }
        }
    }

    close(sd);
    return 0;
}