// receiver.cpp
// Connects to Python EQMX Sender (127.0.0.1:1883)
// Listens for messages using thread, prints to console.
//
// Linux/Mac:
//     g++ receiver.cpp -o receiver
// Windows:
//     g++ receiver.cpp -o receiver.exe -lws2_32

#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <cstring>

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

void listen_thread(int sock) {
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
            std::cout << "[Python Sender] " << buffer << std::endl;
        }
        else if (bytes == 0) {
            std::cout << "[INFO] Connection closed by Python sender.\n";
            running = false;
            break;
        }
        else {
            std::cerr << "[ERROR] Receive failed.\n";
            running = false;
            break;
        }
    }
}


int flag_older = 1;
int  _runeqmx() {
    const char* SERVER_IP = "127.0.0.1";
    const int SERVER_PORT = 1883;

#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Error: Could not create socket\n";
        return 1;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

    std::cout << "Connecting to Python EQMX sender at " << SERVER_IP << ":" << SERVER_PORT << "...\n";
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        std::cerr << "Connection failed. Ensure sender.py is running.\n";
#ifdef _WIN32
        closesocket(sock);
        WSACleanup();
#else
        close(sock);
#endif
        return 1;
    }

    std::cout << "Ok -> Connected! Waiting for messages...\n";

    std::thread t(listen_thread, sock);

    // Keep running until user types exit
    std::string cmd;
    while (running) {
        std::getline(std::cin, cmd);
        if (cmd == "exit" || cmd == "quit") {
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
    if (t.joinable()) t.join();

    std::cout << "Disconnected.\n";
}
#include "EqmxClientAuth.h"
#include "RunnigCommI.h"
#include "eqmx_comm.h"
#include "EqmxConnRun.h"
int main() {

   // mainauth();
    std::thread t0(_runeqmx_com , 10);
    t0.join();
    std::thread t2(testcomm);
    t2.join();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  //  std::thread t1(mainauth);
   // t1.join();
   
   
    return 0;
}
