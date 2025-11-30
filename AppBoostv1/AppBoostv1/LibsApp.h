#pragma once
#define WIN32_LEAN_AND_MEAN


#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>
#include <sstream>
#include <map>
#include <iomanip>
#include <array>



#include <functional>
#include <condition_variable>
#include <mutex>
#include <chrono>
#include <atomic>
#include <fstream>
#include <future>
#include <queue>
#include  <map>
#include  <vector>
#include  <array>
#include  <ctime>
#if defined (_WIN32)
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <windows.h>
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

#endif
