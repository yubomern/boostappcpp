#pragma once
/*#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <mutex>
#include <vector>
#include <map>
#include <atomic>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// ======================= Config Singleton =======================
class Config {
private:
    std::map<std::string, std::string> data;
    static Config* instance;
    Config() {}
public:
    static Config* getInstance() {
        static std::mutex mtx;
        std::lock_guard<std::mutex> lock(mtx);
        if (!instance) instance = new Config();
        return instance;
    }

    bool load(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '[') continue;
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                data[line.substr(0, pos)] = line.substr(pos + 1);
            }
        }
        file.close();
        return true;
    }

    std::string get(const std::string& key, const std::string& def = "") {
        return data.count(key) ? data[key] : def;
    }
};
Config* Config::instance = nullptr;

// ======================= Client Interface =======================
class Client {
public:
    virtual void connectToServer() = 0;
    virtual void receiveMessages() = 0;
    virtual ~Client() {}
};

// ======================= TCP Client Implementation =======================
class TcpClient : public Client {
private:
    std::string host;
    int port;
    int sockfd;
    std::string username;
    std::string password;

public:
    TcpClient(const std::string& h, int p, const std::string& user, const std::string& pass)
        : host(h), port(p), sockfd(-1), username(user), password(pass) {
    }

    void connectToServer() override {
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            std::cerr << "❌ Socket creation failed\n";
            return;
        }

        sockaddr_in serv_addr{};
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);
        inet_pton(AF_INET, host.c_str(), &serv_addr.sin_addr);

        if (connect(sockfd, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
            std::cerr << "❌ Connection failed to " << host << ":" << port << "\n";
            close(sockfd);
            return;
        }

        std::cout << "✅ Connected to EQMX server (" << host << ":" << port << ")\n";

        std::string loginMsg = "LOGIN " + username + ":" + password + "\n";
        send(sockfd, loginMsg.c_str(), loginMsg.size(), 0);
    }

    void receiveMessages() override {
        char buffer[1024];
        while (true) {
            memset(buffer, 0, sizeof(buffer));
            int bytes = ::(sockfd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0) {
                std::cerr << "❌ Disconnected from server\n";
                break;
            }
            std::cout << "📩 Received: " << buffer << std::endl;
        }
        closesocket(sockfd);
    }
};

// ======================= Factory Pattern =======================
class ClientFactory {
public:
    static Client* createClient(const std::string& type) {
        Config* cfg = Config::getInstance();
        std::string host = cfg->get("host", "127.0.0.1");
        int port = std::stoi(cfg->get("port", "1883"));
        std::string user = cfg->get("username", "guest");
        std::string pass = cfg->get("password", "guest");

        if (type == "tcp") {
            return new TcpClient(host, port, user, pass);
        }
        return nullptr;
    }
};

// ======================= Thread Manager =======================
void clientThread(int id) {
    Client* client = ClientFactory::createClient("tcp");
    if (!client) return;
    client->connectToServer();
    client->receiveMessages();
    delete client;
}

// ======================= Main =======================
int mainsecure() {
    Config* cfg = Config::getInstance();
    if (!cfg->load("conf_auth.txt")) {
        std::cerr << "❌ Failed to load conf_auth.txt\n";
        return 1;
    }

    int num_clients = 2; // Example: two clients
    std::vector<std::thread> threads;

    for (int i = 0; i < num_clients; ++i) {
        threads.emplace_back(clientThread, i + 1);
    }

    for (auto& t : threads) t.join();

    return 0;
}
*/


#include <iostream>
#include <stdio.h>
#include <string.h>
int run_app(const  std::string& cmd)
{
    FILE* fpfile;
    fpfile = _popen(cmd.c_str(), "r");
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fpfile)) {

        std::cout << "excute " << std::endl;
    }

}

int _secure(int a) {
    return a == 10 ? 1 : 0;
}