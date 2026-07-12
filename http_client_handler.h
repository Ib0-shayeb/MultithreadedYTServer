#ifndef HTTP_HANDLER_H
#define HTTP_HANDLER_H

#include "net_utils.h"
#include <iostream>
#include <sys/types.h>
#include <unistd.h>

void handle_client(int client_sock);

#endif