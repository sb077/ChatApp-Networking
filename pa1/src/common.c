#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdbool.h>
#include <sys/select.h>
#include "../include/global.h"
#include "../include/logger.h"
#include "../include/common.h"

void * host__get_in_addr(struct sockaddr * sa) {
    if (sa -> sa_family == AF_INET) {
        return &(((struct sockaddr_in * ) sa) -> sin_addr);
    }
    return &(((struct sockaddr_in6 * ) sa) -> sin6_addr);
}

bool host__check_valid_ip_addr(char ip_addr[VARSIZE]) {
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip_addr, & (sa.sin_addr));
    return result != 0;
}

void host__set_hostname_and_ip(struct host * h) {
    char hostbuffer[VARSIZE];
    char * IPbuffer;
    struct hostent * host_entry;
    int hostname;


    hostname = gethostname(hostbuffer, sizeof(hostbuffer));


    host_entry = gethostbyname(hostbuffer);
    memcpy(h -> ip_addr, inet_ntoa( * ((struct in_addr * ) host_entry -> h_addr_list[0])), sizeof(h -> ip_addr));
    memcpy(h -> hostname, hostbuffer, sizeof(h -> hostname));
    return;
}



void host__send_command(int fd, char msg[]) {
    int rv;
    if (rv = send(fd, msg, strlen(msg) + 1, 0) == -1) {
        // printf("NOTHING SHOULD HAPPEN IN THIS CASE")
    }
}




void execute_command(char command[], int requesting_client_fd) {
    host__execute_command(command, requesting_client_fd);
    if (localhost -> is_server) {
        server__execute_command(command, requesting_client_fd);
    } else {
        client__execute_command(command);
    }
    fflush(stdout);
}



void host__execute_command(char command[], int requesting_client_fd) {
    if (strstr(command, "AUTHOR") != NULL) {
        host__print_author();
    } else if (strstr(command, "IP") != NULL) {
        host__print_ip_address();
    } else if (strstr(command, "PORT") != NULL) {
        host__print_port();
    }
    fflush(stdout);
}



void host__print_author() {
    cse4589_print_and_log("[AUTHOR:SUCCESS]\n");
    cse4589_print_and_log("I, sataakshi and geetansh, have read and understood the course academic integrity policy.\n");
    cse4589_print_and_log("[AUTHOR:END]\n");
}



void host__print_ip_address() {
    cse4589_print_and_log("[IP:SUCCESS]\n");
    cse4589_print_and_log("IP:%s\n", localhost -> ip_addr);
    cse4589_print_and_log("[IP:END]\n");
}



void host__print_port() {
    cse4589_print_and_log("[PORT:SUCCESS]\n");
    cse4589_print_and_log("PORT:%s\n", localhost -> port_num);
    cse4589_print_and_log("[PORT:END]\n");
}


void host__print_list_of_clients() {
    cse4589_print_and_log("[LIST:SUCCESS]\n");

    struct host * temp = clients;
    int id = 1;
    while (temp != NULL) {

        if (temp -> logged_in_or_not) {
            cse4589_print_and_log("%-5d%-35s%-20s%-8s\n", id, temp -> hostname, temp -> ip_addr, (temp -> port_num));
            id = id + 1;
        }
        
        temp = temp -> next_host;
    }

    cse4589_print_and_log("[LIST:END]\n");
}
