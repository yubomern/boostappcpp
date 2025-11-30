#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#if defined (_WIN32)
#include  <WinSock2.h>
#include <WS2tcpip.h>
#include <Windows.h>
#pragma comment(lib, "ws2_32.lib")
#else 
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#endif 

#define HOST "127.0.0.1"
#define PORT 1883 
#define MAX_BUFFER_SIZE 2048
std::atomic<bool> running_eqmx(true);
//typedef struct Cmd Cmd;
std::mutex _mtx;
struct Cmd_ {

	int id_db = 0;
	int code = 0;
	int idDevice = 0;
	int arg;
	std::string payload;
};





Cmd_ cmds[3] = {
	{1,1200,147,1201,"handler_getAllPartitions"},
	{2,1310,147,1310,"handler_disarmPartition"},
	{3,1301,147,1301,"handler_armAway"},

};


