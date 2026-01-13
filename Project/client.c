/*
Justin Synnott
I pledge my honor that I have abided by the Stevens Honor System
*/

#include <stdio.h>  
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

void display_help(char** argv){
    printf("Usage: %s [-i IP_address] [-p port_number] [-h]\n\n", argv[0]);
    printf("   -i IP_address \t Default to \"127.0.0.1\";\n");
    printf("   -p port_number \t Default to 25555;\n");
    printf("   -h \t\t\t Display this help info.\n");
}

int parse_connect(int argc, char** argv, int* server_fd){

    char* IP_address = "127.0.0.1";
    int port_number = 25555;

    int opt;
    while((opt = getopt(argc, argv, ":i:p:h")) != -1){
        switch(opt){
            case 'i':
                IP_address = optarg;
                break;
            case 'p':
                port_number = atoi(optarg);
                break;
            case 'h':
                display_help(argv);
                exit(EXIT_SUCCESS);
            case ':':
                printf("Option needs arguement: %c\n", opt);
                break;
            case '?':
                printf("Error: Unknown option '-%c' received.\n", optopt);
                exit(EXIT_FAILURE);
        }
    }

    struct sockaddr_in server_addr;
    socklen_t addr_size = sizeof(server_addr);

    *server_fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_number);
    server_addr.sin_addr.s_addr = inet_addr(IP_address);

    connect(*server_fd, (struct sockaddr*)&server_addr, addr_size);

    int recvbytes = 0;
    char buffer[1300];
    char name[1024];

    recvbytes = recv(*server_fd, buffer, 1300, 0);
    buffer[recvbytes] = 0;
    printf("%s", buffer);
    scanf("%s", name);
    printf("\n");
    send(*server_fd, name, strlen(name), 0);

    fd_set active_fds;
    FD_ZERO(&active_fds);
    FD_SET(*server_fd, &active_fds);
    FD_SET(STDIN_FILENO, &active_fds);

    while(1){
        fflush(stdin);

        select(*server_fd + 1, &active_fds, NULL, NULL, NULL);

        if (FD_ISSET(*server_fd, &active_fds)) {
            recvbytes = recv(*server_fd, buffer, 1300, 0);
            buffer[recvbytes] = 0;
            if(recvbytes == 0)
                break;
            printf("%s\n", buffer);
        }

        if (FD_ISSET(STDIN_FILENO, &active_fds)) {
            scanf("%s", buffer);
            printf("\n");
            send(*server_fd, buffer, strlen(buffer), 0);
        }

        // Reset fd set
        FD_ZERO(&active_fds);
        FD_SET(*server_fd, &active_fds);
        FD_SET(STDIN_FILENO, &active_fds);
    }

    close(*server_fd);
    FD_ZERO(&active_fds);

    return 0;

}

int main(int argc, char** argv){

    int server_fd;
    parse_connect(argc, argv, &server_fd);

}