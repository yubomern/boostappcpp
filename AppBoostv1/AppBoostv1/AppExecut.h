#pragma once

#include "LibsApp.h"


template  <typename T>
std::string typeToStr(T t)
{
	std::stringstream ss(t);
	return ss.str();
}



class ThreadManagerSingleton {

public :
	// Delete copy constructor and assignment operator
	ThreadManagerSingleton(const ThreadManagerSingleton&) = delete;
	ThreadManagerSingleton& operator=(const ThreadManagerSingleton&) = delete;
	ThreadManagerSingleton(ThreadManagerSingleton&&) = delete;
	ThreadManagerSingleton& operator=(ThreadManagerSingleton&&) = delete;
	static ThreadManagerSingleton& getInstance() {
		static  ThreadManagerSingleton instance; // Guaranteed to be thread-safe in C++11
		return instance;
	}
	// Method to queue an async task
	void queueTask(std::function<void(int)> task);
	void startWorkerThreads(size_t numThreads = 2);
	void stopWorkerThreads();


private  :

	void workerLoop();
	ThreadManagerSingleton() = default;
	std::mutex _mtx;
	std::condition_variable cv_;
	std::atomic<bool> stop{ false };
	std::queue <std::function<void(int)>> tasks_;
	std::vector<std::thread> worker_thread;
	int  _s;
	std::string _app_id;
	std::ofstream _off;

	void logger_(const std::string& msg_log);


};