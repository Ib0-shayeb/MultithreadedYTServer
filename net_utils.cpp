#include "net_utils.h"

int recv_all(int sockfd, void *buffer, size_t length) {
    char *ptr = (char*) buffer;
    size_t total_received = 0;
    
    while (total_received < length) {
        ssize_t bytes = recv(sockfd, ptr + total_received, length - total_received, 0);
        if (bytes <= 0) {
            return bytes; // Returns 0 on disconnect, -1 on error
        }
        total_received += bytes;
    }
    return 1;
}

int send_all(int sockfd, const void *buffer, size_t length) {
    const char *ptr = (const char*) buffer;
    size_t total_sent = 0;
    
    while (total_sent < length) {
        ssize_t bytes = send(sockfd, ptr + total_sent, length - total_sent, 0);
        if (bytes <= 0) {
            return bytes; 
        }
        total_sent += bytes;
    }
    return 1;
}

std::string recv_http_request(int client_sock) {
    std::string request = "";
    char buffer[PAGESIZE];
    size_t search_start = 0;

    while (true) {
        ssize_t bytes_read = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_read <= 0) {
            break;
        }

        buffer[bytes_read] = '\0';
        request += buffer;

        if (request.length() - bytes_read >= 3) {
            search_start = request.length() - bytes_read - 3;
        }

        if (request.find("\r\n\r\n", search_start) != std::string::npos) {
            break;
        }
    }
    return request;
}