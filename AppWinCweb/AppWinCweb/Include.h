#pragma once
#include <mutex>
#include  <iostream>
#include <condition_variable>
#include <map>
#include <vector>
#include  <string>
#include <cctype>
#include <sstream>
#include <fstream>
#include <thread>
#include <queue>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>


#if defined(_WIN32)
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <Windows.h>
#endif