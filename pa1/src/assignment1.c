/**
 * @assignment1
 * @author  Team Members <sataakshi@buffalo.edu, geetansh@buffalo.edu>
 * @version 1.0
 *
 * @section LICENSE
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details at
 * http://www.gnu.org/copyleft/gpl.html
 *
 * @section DESCRIPTION
 *
 * This contains the main function. Add further description here....
 */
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

#include "../include/global.h"

#include "../include/logger.h"

#include "../include/common.h"
#include "./server.h"
#include "./client.h"

// Initialize Global Variables
struct host *new_client = NULL;
struct host *clients = NULL;
struct host *localhost = NULL;
struct host *server = NULL;
int yes = 1;


/***  HOST INITIALISATION ***/
void host__init(bool is_server, char * port) {
    localhost = malloc(sizeof(struct host));
    memcpy(localhost -> port_num, port, sizeof(localhost -> port_num));
    localhost -> is_server = is_server;
    host__set_hostname_and_ip(localhost);
    if (is_server) {
        server__init();
    } else {
        client__init();
    }
}

/**
 * main function
 *
 * @param  argc Number of arguments
 * @param  argv The argument list
 * @return 0 EXIT_SUCCESS
 */
int main(int argc, char ** argv) {
    /*Init. Logger*/
    cse4589_init_log(argv[2]);

    /*Clear LOGFILE*/
    fclose(fopen(LOGFILE, "w"));

    /*Start Here*/

    if (argc != 3) {
        exit(EXIT_FAILURE);
    }

    // initialise the host. Server if "s" and client if otherwise.
    host__init(strcmp(argv[1], "s") == 0, argv[2]);

    return 0;
}