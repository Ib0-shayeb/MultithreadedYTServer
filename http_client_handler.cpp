#include "http_client_handler.h"

void handle_client(int client_sock) {
    std::string request = recv_http_request(client_sock);
    
    if (!request.empty()) {
        std::cout << "\n--- New Request ---\n" << request << "\n-------------------\n";
    }

    std::string response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Hello from the fully upgraded C++ Server!";

    send_all(client_sock, response.c_str(), response.length());

    
    close(client_sock);
}