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

#define MAX_CONN 3

struct Entry {
    char prompt[1024];
    char options[3][50];
    int answer_idx;
};

struct Player {
    int fd;
    int score;
    char name[128];
};

void display_help(char** argv){
    printf("Usage: %s [-f question_file] [-i IP_address] [-p port_number] [-h]\n\n", argv[0]);
    printf("   -f question_file \t Default to \"questions.txt\";\n");
    printf("   -i IP_address \t Default to \"127.0.0.1\";\n");
    printf("   -p port_number \t Default to 25555;\n");
    printf("   -h \t\t\t Display this help info.\n");
}

int read_questions(struct Entry* arr, char* filename){

    int question_count = 0;
    FILE* qFile;

    if((qFile = fopen(filename, "r")) == NULL)
        perror("fopen");


    //Checks for and stores prompt
    while(fgets(arr[question_count].prompt, 1024, qFile)){

        //Stores options line then splits
        char options[150];
        fgets(options, 150, qFile);

        strcpy(arr[question_count].options[0], strtok(options, " "));
        strcpy(arr[question_count].options[1], strtok(NULL, " "));
        strcpy(arr[question_count].options[2], strtok(NULL, " "));
        arr[question_count].options[2][strlen(arr[question_count].options[2])-1] = 0;

        //Stores answer and finds matches with option
        char answer[50];
        fgets(answer, 50, qFile);
        answer[strlen(answer)-1] = 0;
        for(int i = 0; i < MAX_CONN; i++){
            if(strcmp(answer, arr[question_count].options[i]) == 0){
                arr[question_count].answer_idx = i;
                break;
            }
        }

        question_count++;

        //Increments down to space seperating questions, if none break
        char buff[50];
        if(fgets(buff, 50, qFile) == NULL)
            break;

    }

    return question_count;

}

int prep_fds(fd_set* active_fds, int server_fd, int* client_fds){

    FD_ZERO(active_fds);
    FD_SET(server_fd, active_fds);

    int max_fd = server_fd;
    for(int i = 0; i < MAX_CONN; i++){
        if(client_fds[i] > -1)
            FD_SET(client_fds[i], active_fds);
        if(client_fds[i] > max_fd)
            max_fd = client_fds[i];
    }

    return max_fd;

}

struct Player get_player(int fd, struct Player* parr){
    for(int i = 0; i < MAX_CONN; i++){
        if(fd == parr[i].fd)
            return parr[i];
    }
}

void close_connections(int server_fd, int* client_fds, fd_set* active_fds){
    
    close(server_fd);

    for(int i = 0; i < MAX_CONN; i++){
        if(client_fds[i] > -1){
            close(client_fds[i]);
            FD_CLR(client_fds[i], active_fds);
            client_fds[i] = -1;
        }
    }
    
    FD_ZERO(active_fds);

}

int main(int argc, char** argv){

    char* question_file = "questions.txt";
    char* IP_address = "127.0.0.1";
    int port_number = 25555;

    int opt;
    while((opt = getopt(argc, argv, ":f:i:p:h")) != -1){
        switch(opt){
            case 'f':
                question_file = optarg;
                break;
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

    //Server setup: socket creation, bind, and listen

    int server_fd;
    int in_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in in_addr;
    socklen_t addr_size = sizeof(in_addr);
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int optval = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_number);
    server_addr.sin_addr.s_addr = inet_addr(IP_address);

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    if(listen(server_fd, MAX_CONN) == 0)
        printf("Welcome to 392 Trivia!\n");
    else perror("listen");

    //Reading Question Database
    struct Entry question_arr[50];
    int num_questions = read_questions(question_arr, question_file);

    //Game Vars
    struct Player players[3];
    int players_ready = 0;
    int question_no = 1;
    int game_started = 0;
    int send_question = 1;
    int question_answered = 0;

    //Accepting Players
    int client_fds[MAX_CONN];
    fd_set active_fds;
    int nconn = 0;
    for(int i = 0; i < MAX_CONN; i++) client_fds[i] = -1;

    while(1){
        
        //END CONDITION
        if(question_no > num_questions){
            //Finds player with highest score
            int high_score = players[0].score; 
            for(int i = 1; i < MAX_CONN; i++){
                if(players[i].score > high_score)
                    high_score = players[i].score;
            }

            //Prints the players with the highest score(s)
            for(int i = 0; i < MAX_CONN; i++){
                if(high_score == players[i].score)
                    printf("Congrats, %s!\n", players[i].name);
            }

            //Closes all connections

            close_connections(server_fd, client_fds, &active_fds);

            break;

        }

        //Question, Options, Answer Vars
        char* question = question_arr[question_no-1].prompt;
        char* option1 = question_arr[question_no-1].options[0];
        char* option2 = question_arr[question_no-1].options[1];
        char* option3 = question_arr[question_no-1].options[2];
        char* answer = question_arr[question_no-1].options[question_arr[question_no-1].answer_idx];

        //Send Questions (AT TOP TO AVOID GETTING STUCK AT SELECT)
        if(game_started == 1 && send_question == 1){

            printf("Question %d: %s", question_no, question);
            printf("1: %s\n", option1);
            printf("2: %s\n", option2);
            printf("3: %s\n", option3);

            char prompt[1300];
            snprintf(prompt, 1300, "Question %d: %sPress 1: %s\nPress 2: %s\nPress 3: %s\n", question_no, question, option1, option2, option3);
            for(int i = 0; i < MAX_CONN; i++){
                send(client_fds[i], prompt, 1300, 0);
            }

            send_question = 0;
            question_answered = 0;
            continue;

        }

        int max_fd = prep_fds(&active_fds, server_fd, client_fds);
        select(max_fd+1, &active_fds, NULL, NULL, NULL);

        ////Accepts new connections, intializes player fds, and sends name prompts
        if(FD_ISSET(server_fd, &active_fds) && game_started == 0){

            //if space add new player
            if(nconn < MAX_CONN){
                if((in_fd = accept(server_fd, (struct sockaddr*)&in_addr, &addr_size)) == -1){
                    perror("accept");
                    continue;
                }

                printf("New connection detected!\n");

                for(int i = 0; i < MAX_CONN; i++){
                    if(client_fds[i] == -1){
                        client_fds[i] = in_fd;
                        players[i].fd = in_fd;
                        break;
                    }
                }

                char* name_prompt = "Please type your name: ";
                send(in_fd, name_prompt, strlen(name_prompt), 0);
                nconn++;
                continue;
            }

            //Handles Max Connection Case
            else{
                if((in_fd = accept(server_fd, (struct sockaddr*)&in_addr, &addr_size)) != -1){
                    close(in_fd);
                    printf("Max connection reached!\n");
                }
            }

        }
        
        //Client Communications
        for(int i = 0; i < MAX_CONN; i++){
            if(client_fds[i] > -1 && FD_ISSET(client_fds[i], &active_fds)){
                char buffer[1024];
                int recvbytes = recv(client_fds[i], buffer, 1024, MSG_DONTWAIT);
                //Disconnected
                if(recvbytes == 0){
                    if(game_started == 1){
                        close_connections(server_fd, client_fds, &active_fds);
                        return 0;
                    }
                    close(client_fds[i]);
                    FD_CLR(client_fds[i], &active_fds);
                    client_fds[i] = -1;
                    nconn--;
                    printf("Lost connection!\n");
                }
                else {
                    //Catching players names, Starts when 3 players are entered
                    if(players_ready < MAX_CONN){
                        buffer[recvbytes] = 0;
                        printf("Hi %s!\n", buffer);
                        strcpy(players[i].name, buffer);
                        players_ready++;
                        if(players_ready == MAX_CONN){
                            game_started = 1;
                            printf("\nThe game starts now!\n\n");
                        }
                        continue;
                    }
                    
                    //Answer Handler
                    while(question_answered == 0){
                        for(int i = 0; i < MAX_CONN; i++){
                            if(client_fds[i] > -1 && FD_ISSET(client_fds[i], &active_fds)){
                                int ans_choice = atoi(buffer);
                                if(ans_choice == question_arr[question_no-1].answer_idx+1)
                                    players[i].score += 1;
                                else players[i].score -= 1;
                                question_answered = 1;
                                break;
                            }
                        }
                    }
                        
                    char prompt[100];
                    snprintf(prompt, 100, "Correct Answer: (%d) %s\n\n", question_arr[question_no-1].answer_idx+1, answer);

                    printf("\n%s", prompt);
                    for(int i = 0; i < MAX_CONN; i++){
                        send(client_fds[i], prompt, 1300, 0);
                    }

                    send_question = 1;
                    question_no++;

                }

            }
        }

    }

    return 0;


}