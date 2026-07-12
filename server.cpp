#include <iostream>
#include <string>
#include <thread>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "thread_pool.h"
#include "http_client_handler.h"
#include "net_utils.h"
#include <csignal>



#define USAGE_STRING "serverAddress"
#define DESIRED_PORT 3500
#define BACKLOG 100 

int serverSock = -1;

void handle_sigint(int sig) {
    std::cout << "\nCaught signal " << sig << " (Ctrl+C). Shutting down gracefully...\n";
    if (serverSock != -1) {
        close(serverSock);
    }
    exit(EXIT_SUCCESS); 
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " " << USAGE_STRING << "\n";
        return EXIT_FAILURE;
    }

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr)); 
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(DESIRED_PORT);
    
    if (inet_pton(AF_INET, argv[1], &serverAddr.sin_addr) <= 0) {
        perror("Invalid server address");
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_sigint);
    serverSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSock < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    if (bind(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(serverSock);
        return EXIT_FAILURE;
    }

    if (listen(serverSock, BACKLOG) < 0) {
        perror("Listen failed");
        close(serverSock);
        return EXIT_FAILURE;
    }

    size_t num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 8;
    
    //  "... - 1" for main accept() loop
    thread_pool pool(num_threads - 1); 

    std::cout << "Booting Thread Pool with " << (num_threads - 1) << " worker threads...\n";
    std::cout << "Server listening on " << argv[1] << ":" << DESIRED_PORT << "...\n";

    while (true) {
        struct sockaddr_in clientAddr;
        socklen_t clientAddrLen = sizeof(clientAddr);
        
        int clientSock = accept(serverSock, (struct sockaddr *)&clientAddr, &clientAddrLen);
        if (clientSock < 0) {
            perror("Accept failed, continuing...");
            continue; 
        }

        pool.enqueue([clientSock]() {
            handle_client(clientSock);
        });
    }

    close(serverSock);
    return EXIT_SUCCESS;
}