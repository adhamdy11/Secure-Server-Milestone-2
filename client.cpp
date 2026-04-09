#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "security.h"

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    connect(sock, (struct sockaddr*)&server_address, sizeof(server_address));

    std::string user, pass;
    std::cout << "Username: ";
    std::cin >> user;
    std::cout << "Password: ";
    std::cin >> pass;

    std::string login = user + " " + pass;
    send(sock, login.c_str(), login.length(), 0);

    int bytes = read(sock, buffer, BUFFER_SIZE - 1);
    buffer[bytes] = '\0';

    std::cout << "Server: " << buffer << std::endl;

    if (std::string(buffer) != "LOGIN_OK") {
        close(sock);
        return 0;
    }

    std::cin.ignore();

    std::string msg;
    std::cout << "Message: ";
    std::getline(std::cin, msg);

    std::string encrypted = aes_encrypt(msg);
    send(sock, encrypted.c_str(), encrypted.length(), 0);

    close(sock);
    return 0;
}
