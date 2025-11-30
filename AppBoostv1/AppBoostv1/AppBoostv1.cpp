// AppBoostv1.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//
//  App_cmd_axpro
#include <iostream>
#include <nlohmann/json.hpp>
#include  <string>
#include <sstream>
#include <map>
#include  <vector>
#include  <fstream>
#include  <mutex>
#include <condition_variable>
#include  <atomic>
#include  <queue>
#include <functional>
#include  <future>
#include  <thread>
#include  <ctime>
#include <memory>
#include "Include.h"
#include "AppTask.h"
std::mutex _mtx;

namespace json_app = nlohmann;


class ILogger {

public  :
    virtual ~ ILogger() = default;
    virtual  void Log_msg(const std::string& msg) = 0;

};


class LoggerApp : public  ILogger {

public  :

    LoggerApp(const  LoggerApp&) = delete;
    LoggerApp& operator =  (const LoggerApp&) = delete;
    LoggerApp() = default;
    static std::shared_ptr  <LoggerApp>& instance() {
      std::shared_ptr   <LoggerApp>  logapp;
        return logapp; 
    }

       inline void Log_msg(const std::string& msg) override {
         {
             std::lock_guard<std::mutex> lk(mtx_);
             std::cout << " logger start" << std::endl;
             std::this_thread::sleep_for(std::chrono::microseconds(100));
         }
         std::ofstream of_("logger_app.txt", std::ios::app);

         tm tt;
         localtime_s(&tt, &tt_);
         char buffer[1024];
         asctime_s(buffer, sizeof(buffer), &tt);
         of_ << "time excution is  " << buffer << "\n";
         of_ << msg << "\n";


    }
private  :
    std::mutex  mtx_;
    time_t  tt_ = time(nullptr ); 


};



static std::shared_ptr <LoggerApp> &loggApp = LoggerApp::instance();

std::string  AppJson(const std::string filename ,json_app::json& json_data) {

    std::ifstream if_(filename);
    std::stringstream ss;
    std::string line;
    if (!if_) return "error  handling";
    std::map<std::string, std::string> data_map;
    while (std::getline(if_, line)) {
        std::lock_guard<std::mutex> lk(_mtx);
        auto pos = line.find("=");
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string bvalue = line.substr(pos + 1);
            data_map[key] = bvalue;
        }
        else continue;
        


    }
    if (!data_map.empty())
    {

        try {

            for (auto& [k, v] : data_map) {
                json_data[k] = v;
            }
        }
        catch (std::exception& e) {
            std::cerr << "error handling" << std::endl;
            
        }
    }
    if(if_.is_open())
    if_.close();
    //loggApp.get()->Log_msg("finished excution");
    return "ok";

}
std::atomic <int>  mtest{ 0 };
class ThreadPool {
private  :
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> jobs;
    std::mutex _mtx;
    std::condition_variable cv_;
    std::atomic<bool> running{ false };
    int _f;
    void workerLoop() {
        while (true) {
            std::function<void()> job;
            {
                std::unique_lock <std::mutex> lk(_mtx);
                cv_.wait(lk, [&] {
                    return !jobs.empty() || !running;
                    });
                if (!running && jobs.empty()) break;
                job = jobs.front();
                jobs.pop();

            }
            job();
        }
    }

public :

    ThreadPool(size_t threadCounter = std::thread::hardware_concurrency())
    {
        _f = -1;
        //LoggerApp::instance().get()->Log_msg("start pool safe");
       // LoggerApp::instance()->Log_msg("start poll safe");
        running.store(true);
        std::cout << running.load() << std::endl;
        for (size_t i = 0; i < threadCounter; i++)
            workers.emplace_back(&ThreadPool::workerLoop, this);
        mtest++;

    }
    void enqueue(std::function <void()> func)
    {
        {
            std::unique_lock<std::mutex> lk(_mtx);
            jobs.push(func);

        }
        mtest++;
        cv_.notify_one();
    }
    ~ThreadPool() {
        _f = 1;
        {
            std::unique_lock<std::mutex> lk(_mtx);
            running.store(false);

        }
        cv_.notify_all();
        for (auto& t : workers)
            if (t.joinable()) t.join();
    }


};

void mfile_reader() {

    auto t_ = std::chrono::steady_clock::now();

    while (true) {
        std::cout << "hello " << std::endl;
         
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        auto tt = std::chrono::steady_clock::now();
        auto duration_ = std::chrono::duration_cast<std::chrono::milliseconds>(tt - t_);
        std::cout << duration_.count() << std::endl;
        std::cout << mtest << " * " << std::endl;
        for (int i = 0; i < mtest; i++)
            std::cout << "=";

        if (mtest.load() >= 4) break;

    }
}
int flag_interface = 12 << 1;
void run_appwin() {

    std::future <int>  pwind_ = std::async(std::launch::async, mainWinapp);



    flag_interface =  pwind_.get();

}

typedef struct ConfEqmx {
    int port;
    std::string _host;
    std::string clinet_id;

}cfgEqmx;

static cfgEqmx eqmxcf{};
std::mutex _wref;
static MqttSimpleClient *mqttClient;
void connect_id() {

    std::ifstream od_("eqmx_conf.txt");
    std::string client_id = "appclient_0", _host="127.0.0.1";
    int port = 1883;
    if (!od_) {
        eqmxcf.clinet_id = client_id;
        eqmxcf.port = port;
        eqmxcf._host = _host;
        std::cout << "error opened   file" << std::endl;


    }
    else {
        std::string  line;
        while (std::getline(od_, line)) {
            std::lock_guard<std::mutex> l(_wref);
            auto pos = line.find("=");
            std::cout << line << std::endl;
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string val = line.substr(pos + 1);
                std::cout << line << val << " key " << key  << std::endl;
                if (key == "port") eqmxcf.port = std::atoi(val.c_str());
                else if (key == "client_id") eqmxcf.clinet_id = val;
                else if (key == "host") eqmxcf._host = val;
                else continue;


            }


        }
    }

    std::cout  << eqmxcf._host << " " <<  " " << eqmxcf.clinet_id <<  " " << eqmxcf.port << std::endl;
    try {
      mqttClient = new MqttSimpleClient (eqmxcf._host, eqmxcf.port);
        bool mqttOk = mqttClient->connectToServer(eqmxcf.clinet_id);
    }
    catch (std::exception& e) {
        std::cerr << e.what() << std::endl; 
        mqttClient->disconnect();
    }
    std::cout << "client run" << eqmxcf.clinet_id << std::endl;
    od_.close();
    MessageBoxA(NULL, (LPCSTR) "Test eqmx", (LPCSTR)"client_id",SW_SHOW| SW_NORMAL);
}

#include <stdio.h>
#include  <cstring>

void runnpyapp() {

    FILE* pfile = NULL;
    std::string commande_py = std::string("python sender.py");
    pfile = _popen(commande_py.c_str(), "r");
    if (!pfile) {
        std::cerr << "error opened  " << std::endl;
        return;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), pfile) ){
        std::lock_guard<std::mutex> lk(_wref);
        std::cout << "ruunig app.py " << std::endl;
        std::cout << buffer << std::endl;

    }
    _pclose(pfile);

}
#include "Reciverapp.h"
#include "AppExecut.h"


void _m_riun()
{


    ThreadManagerSingleton& ins_ = ThreadManagerSingleton::getInstance();
    ins_.startWorkerThreads(2);
    // Enqueue some tasks (e.g., from an async function or main thread)
    auto async_task = [](int a = 10 ) {
        std::this_thread::sleep_for(std::chrono::seconds(a));
        std::cout << "Async task executed in thread: " << std::this_thread::get_id() << std::endl;
        };

    ins_.queueTask(async_task);
    ins_.queueTask(async_task);
    ins_.queueTask(async_task);

    // The main thread can continue its work and eventually stop the workers
    std::this_thread::sleep_for(std::chrono::seconds(3)); // Give time for tasks to run
    ins_.stopWorkerThreads(); // This wi 
}
int main()
{


    int counter = 10;
    ThreadPool threadPool(counter );
    
    json_app::json j;
    AppJson("conf.txt", j);
    std::cout << j.dump(0) << std::endl;
    //_m_riun();
    threadPool.enqueue(mainclient);
    threadPool.enqueue(_m_riun);

    std::this_thread::sleep_for(std::chrono::nanoseconds(10));
    threadPool.enqueue(mfile_reader);
    threadPool.enqueue([=] {std::cout << "app 1" << mtest.load() << std::endl; });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    threadPool.enqueue([=] {std::cout << "app 2" << mtest.load() << std::endl; });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    threadPool.enqueue([=] {std::cout << "app 3" << mtest<< std::endl; });
    //mfile_reader
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    threadPool.enqueue([=] {
        std::cout << j.dump() << std::endl;
        std::string fmsg = std::string("app json loading");
       // loggApp->Log_msg(fmsg);
        std::cout << mtest.load() << std::endl;

        });
   
    threadPool.enqueue(runnpyapp);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    threadPool.enqueue(run_appwin);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    threadPool.enqueue(connect_id);
    std::cout << "flags  is" << flag_interface << std::endl;
    // mainrun 
    threadPool.enqueue(mainrun);
    std::this_thread::sleep_for(std::chrono::microseconds(100));
    std::ofstream of_("app_jos.json");
    if(of_.is_open())
    of_ << j.dump(0) << "\n";
    if(of_.is_open())
    of_.close();
    std::cout << "Hello World!\n";
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
