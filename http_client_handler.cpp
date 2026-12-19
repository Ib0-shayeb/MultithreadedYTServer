#include "http_client_handler.h"

void handle_client(int client_sock) {
    std::string request = recv_http_request(client_sock);
    
    if (!request.empty()) {
        std::cout << "\n--- New Request ---\n" << request << "\n-------------------\n";
    }

    static const std::string body = "Hello from the upgraded C++ Server!";
    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "Connection: close\r\n"
        "\r\n" +
        body;

    if (!request.empty()) {
        send_all(client_sock, response.c_str(), response.size());
    }

    close(client_sock);
}