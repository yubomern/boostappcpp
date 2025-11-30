#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <string>
#include <atomic>
#include <map>
#include <mutex>
#include <vector>
#include <chrono>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

class Config {
public:
    std::string host;
    int port;
    std::string username;
    std::string password;

    bool load(const std::string& path) {
        std::ifstream f(path);
        if (!f.is_open()) return false;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty() || line[0] == '#') continue;
            auto pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            if (key == "host") host = val;
            else if (key == "port") port = std::stoi(val);
            else if (key == "username") username = val;
            else if (key == "password") password = val;
        }
        return true;
    }
};

class SocketClient {
private:
#ifdef _WIN32
    SOCKET sock;
#else
    int sock;
#endif
    std::atomic<bool> running{ false };
    std::thread recvThread;
    std::mutex print_mtx;

public:
    SocketClient() : sock(-1) {}

    bool connectToServer(const std::string& host, int port) {
#ifdef _WIN32
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
        sock = ::socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            std::cerr << "Socket creation failed\n";
            return false;
        }

        sockaddr_in serv{};
        serv.sin_family = AF_INET;
        serv.sin_port = htons(port);
        if (inet_pton(AF_INET, host.c_str(), &serv.sin_addr) <= 0) {
            std::cerr << "Invalid address\n";
            return false;
        }

        if (::connect(sock, (sockaddr*)&serv, sizeof(serv)) < 0) {
            std::cerr << "Connection failed\n";
            return false;
        }
        return true;
    }

    bool sendAuth(const std::string& user, const std::string& pass) {
        std::string authLine = "AUTH " + user + " " + pass + "\n";
        if (::send(sock, authLine.c_str(), (int)authLine.size(), 0) < 0) {
            std::cerr << "Send auth failed\n";
            return false;
        }

        char buffer[256];
        int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (n <= 0) {
            std::cerr << "No auth response\n";
            return false;
        }
        buffer[n] = '\0';
        std::string resp(buffer);
        if (resp.find("OK") != std::string::npos) {
            std::lock_guard<std::mutex> lock(print_mtx);
            std::cout << "[AUTH] Success!\n";
            return true;
        }
        std::cerr << "[AUTH] Failed: " << resp;
        return false;
    }

    void startReceiver() {
        running = true;
        recvThread = std::thread([this]() {
            char buf[1024];
            while (running) {
                int n = recv(sock, buf, sizeof(buf) - 1, 0);
                if (n <= 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    continue;
                }
                buf[n] = '\0';
                std::lock_guard<std::mutex> lock(print_mtx);
                std::cout << "[RECV] " << buf;
                std::cout.flush();
            }
            });
    }

    void stop() {
        running = false;
#ifdef _WIN32
        closesocket(sock);
        WSACleanup();
#else
        close(sock);
#endif
        if (recvThread.joinable())
            recvThread.join();
    }

    ~SocketClient() {
        stop();
    }
};

int mainauth() {
    Config conf;
    if (!conf.load("conf_auth.txt")) {
        std::cerr << "Failed to load conf_auth.txt\n";
        return 1;
    }

    SocketClient client;
    std::cout << "[INFO] Connecting to " << conf.host << ":" << conf.port << "...\n";
    if (!client.connectToServer(conf.host, conf.port)) {
        std::cerr << "Connection failed.\n";
        return 1;
    }

    if (!client.sendAuth(conf.username, conf.password)) {
        std::cerr << "Authentication failed.\n";
        return 1;
    }

    client.startReceiver();
    std::cout << "[INFO] Listening for broadcast messages...\n";

    // Wait indefinitely (Ctrl+C to stop)
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return 0;
}
