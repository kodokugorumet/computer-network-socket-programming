#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define SOCKET_PORT 1557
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

char* get_time() {
    time_t rawtime;
    struct tm * timeinfo;

    time (&rawtime);
    timeinfo = localtime (&rawtime);
    //printf ("Current local time and date: %s", asctime(timeinfo));

    return asctime(timeinfo);
}

int send_file(int *client_sock, char *filename) {
    FILE *fp = fopen(filename, "rb");
    
    char buf[BUF_SIZE];
    int read_cnt;
    int file_size;
    int network_val;
    int name_len;

    if (fp == NULL) {
        printf("File not found: %s\n", filename);
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    name_len = strlen(filename);
    network_val = htonl(name_len);
    write(*client_sock, &network_val, sizeof(network_val));
    write(*client_sock, filename, name_len);

    network_val = htonl(file_size);
    write(*client_sock, &network_val, sizeof(network_val));

    while (1) {
        read_cnt = fread(buf, 1, BUF_SIZE, fp);

        if (read_cnt > 0) {
            write(*client_sock, buf, read_cnt);
        }

        if (read_cnt < BUF_SIZE) {
            break;
        }
    }

    fclose(fp);
    
    return 0;
}

int main() {
    int sd, ns;
    int len;
    char service_list[256], file_list[256], buf[256];
    char *time_str;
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
    if ((ns = accept(sd, (struct sockaddr *)&client, &len)) == -1) {
            perror("accept");
            exit(1);
    }
    
    strcpy(service_list, "[Service List]\n1. Get Current Time\n2. Download File\n3. Echo Server\nEnter: ");
    strcpy(file_list, "[Available File List]\n1. Book.txt\n2. Linux.png\n3. Go back\nEnter: ");
    while(1) {
        send_message(&ns, service_list);
        get_message(&ns, buf, sizeof(buf));
        
        if (strcmp(buf, "\\service 1") == 0) {
            time_str = get_time();
            send_message(&ns, time_str);
        }
        else if (strcmp(buf, "\\service 2") == 0) {
            send_message(&ns, file_list);
            get_message(&ns, buf, sizeof(buf));
            if (strcmp(buf, "1") == 0) {
                if (send_file(&ns, "Book.txt") == -1) {
                    perror("send_file");
                    exit(1);
                }
            }
            else if (strcmp(buf, "2") == 0) {
                if (send_file(&ns, "Linux.png") == -1) {
                    perror("send_file");
                    exit(1);
                }
            }
            else if (strcmp(buf, "3") == 0) {
                continue;
            }
            else {
                continue;
            }
        }
        else if (strcmp(buf, "\\service 3") == 0) {
            while (1) {
                get_message(&ns, buf, sizeof(buf));
                send_message(&ns, buf);
                if (strcmp(buf, "\\quit") == 0) {
                    break;
                }
            }
        }
        else {
            continue;
        }
        sleep(0);
    }

    close(ns);
    close(sd); 

    return 0;
}