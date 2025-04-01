#ifndef COMMON_H
#define COMMON_H

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define VARSIZE 500
#define MAXMESSAGESIZE (500 * 200)
#define STDIN 0

struct host;
struct message {
    char text[MAXMESSAGESIZE];
    struct host *from_client;
    struct message *next_message;
    bool is_broadcast;
};

struct host {
    char hostname[VARSIZE];
    char ip_addr[VARSIZE];
    char port_num[VARSIZE];
    int num_msg_sent;
    int num_msg_rcv;
    char status[VARSIZE];
    int fd;
    struct host *blocked;
    struct host *next_host;
    bool logged_in_or_not;
    bool is_server;
    struct message *buffer_messages;
};


extern struct host *new_client;  
extern struct host *clients;     
extern struct host *localhost;   
extern struct host *server;      
extern int yes;              

void host__init(bool is_server, char * port);

void execute_command(char command[], int requesting_client_fd);
void host__execute_command(char command[], int requesting_client_fd);


void host__print_author();
void host__print_ip_address();
void host__print_port();
void host__print_list_of_clients();


void *host__get_in_addr(struct sockaddr *sa);
bool host__check_valid_ip_addr(char ip_addr[VARSIZE]);
void host__set_hostname_and_ip(struct host *h);
void host__send_command(int fd, char msg[]);

#endif
