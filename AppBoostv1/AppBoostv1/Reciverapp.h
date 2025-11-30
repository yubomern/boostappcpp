#pragma once
// receiver.cpp
// Connects to Python EQMX sender (127.0.0.1:1883) and listens for messages.
//
// Linux/Mac compile:
//     g++ receiver.cpp -o receiver
// Windows compile:
//     g++ receiver.cpp -o receiver.exe -lws2_32

#include <iostream>
#include <cstring>
#include <string>
#include <thread>
#include <atomic>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

std::atomic<bool> running(true);

void receive_loop(int sock) {
    char buffer[1024];
    while (running) {
        memset(buffer, 0, sizeof(buffer));
#ifdef _WIN32
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#else
        ssize_t bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#endif
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::cout << "[Python] " << buffer << std::endl;
        }
        else if (bytes == 0) {
            std::cout << "Server closed connection.\n";
            running = false;
            break;
        }
        else {
            std::cerr << "Receive error or disconnected.\n";
            running = false;
            break;
        }
    }
}

void  mainclient() {
    const char* SERVER_IP = "127.0.0.1";
    const int SERVER_PORT = 1883;

#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Error creating socket.\n";
        return ;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    std::cout << "Connecting to Python sender at " << SERVER_IP << ":" << SERVER_PORT << "...\n";
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection failed. Make sure Python sender is running.\n";
#ifdef _WIN32
        closesocket(sock);
        WSACleanup();
#else
        close(sock);
#endif
        return ;
    }

    std::cout << "Connected! Waiting for messages...\n";

    std::thread recv_thread(receive_loop, sock);

    // Wait until user types "exit"
    std::string input;
    while (running) {
        std::getline(std::cin, input);
        if (input == "exit" || input == "quit") {
            running = false;
            break;
        }
    }

#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif

    if (recv_thread.joinable()) recv_thread.join();
    std::cout << "Disconnected.\n";
    return ;
}
