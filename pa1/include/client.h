#ifndef CLIENT_H
#define CLIENT_H

void client__init();
int client__register_listener();
int client__connect_server(char server_ip[], char server_port[]);
void client__login(char server_ip[], char server_port[]);
void client_exit();

void client__refresh_client_list(char clientListString[]);
void client__send(char command[]);
void client__handle_receive(char client_ip[], char msg[]);
void client__block_or_unblock(char command[], bool is_a_block);

#endif
