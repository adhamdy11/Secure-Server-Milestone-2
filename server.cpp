#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include <cstdlib>
#include "security.h"

#define PORT 8080
#define BUFFER_SIZE 1024

bool check_user(const std::string& username, const std::string& password) {
    std::ifstream file("users.txt");
    std::string u, p;

    while (file >> u >> p) {
        if (u == username && p == password) {
            return true;
        }
    }
    return false;
}

void* handle_client(void* socket_desc) {
    int client_sock = *(int*)socket_desc;
    free(socket_desc);

    char buffer[BUFFER_SIZE] = {0};

    int bytes = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes <= 0) {
        close(client_sock);
        return nullptr;
    }

    buffer[bytes] = '\0';

    std::stringstream ss(buffer);
    std::string username, password;
    ss >> username >> password;

    if (!check_user(username, password)) {
        std::cout << "Login failed in thread: " << pthread_self() << std::endl;
        send(client_sock, "LOGIN_FAILED", 12, 0);
        close(client_sock);
        return nullptr;
    }

    std::cout << "Login success for " << username 
              << " in thread: " << pthread_self() << std::endl;

    send(client_sock, "LOGIN_OK", 8, 0);

    memset(buffer, 0, BUFFER_SIZE);
    bytes = read(client_sock, buffer, BUFFER_SIZE - 1);

    if (bytes > 0) {
        buffer[bytes] = '\0';

        std::string decrypted = aes_decrypt(buffer);
        std::cout << "Decrypted message: " << decrypted << std::endl;
    }

    close(client_sock);
    return nullptr;
}

int main() {
    int server_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 10);

    std::cout << "Server listening on port 8080..." << std::endl;

    while (true) {
        int* client_ptr = (int*)malloc(sizeof(int));
        *client_ptr = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

        pthread_t t;
        pthread_create(&t, nullptr, handle_client, (void*)client_ptr);
        pthread_detach(t);
    }

    return 0;
}
