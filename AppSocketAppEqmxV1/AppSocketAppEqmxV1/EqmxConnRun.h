#pragma once
#include "Include.h"


std::vector <std::string> split( std::string line,char delim) {
    std::vector<std::string> result;
    std::stringstream ss(line);
    std::string _input;
    while (std::getline(ss, _input, delim)) {
        result.push_back(_input);

    }
    return result;
}

void listen_thread_eqmx(int sock) {
    char buffer[MAX_BUFFER_SIZE];
    while (running) {
        memset(buffer, 0, sizeof(buffer));
#ifdef _WIN32
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#else
        ssize_t bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
#endif
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::cout << "[EQMX Sender] " << buffer << std::endl;
            std::string _data = std::string(buffer, sizeof(buffer)); 
            std::vector <std::string> results = split(_data, ' ');
            std::cout << _data << std::endl;
            for (auto& vc : results) {
                auto pos = vc.find("arg");
                std::lock_guard<std::mutex> lk(_mtx);
                //std::cout <<  vc << std::endl;
                if (pos!=std::string::npos) {
                    auto pos_eq = vc.find("=");
                    if (pos_eq != std::string::npos) {
                        std::string _com = vc.substr(pos_eq + 1);
                        std::cout << "commande arg is  : >> " << _com << std::endl;
                        for (auto& c_ : cmds) {
                             if(c_.arg == std::atoi(_com.c_str()))
                            std::cout << c_.arg << std::endl;
                             std::cout << c_.idDevice << std::endl;
                        }
                    }
                    

                }
            }

        }
        else if (bytes == 0) {
            std::cout << "[INFO] Connection closed by EQMX sender.\n";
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

int _runeqmx_com(int code ) {



#ifdef _WIN32
	WSAData wsa;
   int _m =	WSAStartup(MAKEWORD(2, 2), &wsa);
   if (_m < 0) std::cerr << "error  startdup win sock" << std::endl;
#endif



    int sock_ = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_ < 0) {
        std::cerr << "ERROR could not create socket" << std::endl;
        return  -1; 
    }
    sockaddr_in server_{};
    server_.sin_family = AF_INET;
    server_.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_.sin_addr);

    //server_.sin_addr.s_addr =
    std::cout << "Connecting to  EQMX sender at " << HOST << ":" << PORT << "...\n";

    std::system("color 0b");
    if (connect(sock_, (struct sockaddr*)&server_, sizeof(server_)) < 0) {
        std::cerr << "Connection failed. Ensure sender.py is running.\n";
#ifdef _WIN32
        closesocket(sock_);
        WSACleanup();
#else
        close(sock);
#endif
        return 1;
    }

    std::cout << "Ok -> Connected! Waiting for messages...\n";

    std::thread t(listen_thread_eqmx, sock_);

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
    closesocket(sock_);
    WSACleanup();
#else
    close(sock);
#endif
    if (t.joinable()) t.join();

    std::cout << "Disconnected.\n";

}