#include <iostream>
#include <string.h>
#include <sys/socket.h> // Linux Socket Library
#include <arpa/inet.h>  // Linux Networking
#include <unistd.h>
#include <pthread.h>    // MILESTONE 2: Multi-threading Library
#include <stdlib.h>

#define PORT 8080

// Milestone 2: Function to handle each client in a separate thread
void* handle_client(void* socket_desc) {
    int client_sock = *(int*)socket_desc;
    free(socket_desc);
    char buffer[1024] = {0};

    // 1. Authentication (Logic from Milestone 1)
    read(client_sock, buffer, 1024);
    send(client_sock, "AUTH_OK", 7, 0);

    // 2. Data Exchange
    memset(buffer, 0, 1024);
    read(client_sock, buffer, 1024);
    std::cout << "Message handled in thread: " << pthread_self() << std::endl;

    close(client_sock);
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 10);

    std::cout << "Server Listening for multiple employees..." << std::endl;

    // MILESTONE 2: Infinite loop to accept multiple connections
    while (true) {
        int* client_ptr = (int*)malloc(sizeof(int));
        *client_ptr = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);

        pthread_t sniffer_thread;
        // MILESTONE 2: Create a new thread for every new client
        if (pthread_create(&sniffer_thread, NULL, handle_client, (void*)client_ptr) < 0) {
            perror("Thread creation failed");
            return 1;
        }

        // Detach thread so it cleans up memory automatically
        pthread_detach(sniffer_thread);
    }
    return 0;
}
