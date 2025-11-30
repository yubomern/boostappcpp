#include "AppExecut.h"
#include  <random>
void ThreadManagerSingleton::queueTask(std::function<void(int)> task_)
{
	{
		std::unique_lock<std::mutex> lk(_mtx);
		tasks_.push(std::move(task_));
	}

	cv_.notify_one();

}


void  ThreadManagerSingleton::startWorkerThreads(size_t numth )
{

	for (size_t j = 0; j < numth; j++)
	{
		std::lock_guard<std::mutex> lk(_mtx);
		worker_thread.emplace_back(&ThreadManagerSingleton::workerLoop, this);

	}
}


void ThreadManagerSingleton::stopWorkerThreads()
{

	{
		std::lock_guard<std::mutex> lk(_mtx);
		stop.store(false);
	}
	cv_.notify_all();
	for (auto& th : worker_thread)
		if (th.joinable()) th.join();

}


void ThreadManagerSingleton::workerLoop()
{


	std::mt19937 gen(std::chrono::steady_clock::now().time_since_epoch().count());

	int min_val = 1;
	int max_val = std::max<int>(min_val ,  std::thread::hardware_concurrency());

	std::uniform_int_distribution<int> dist(min_val, max_val);
	
	while (true) {


		int ran_ = dist(gen);


		std::function<void(int)> _task;
		{
			std::unique_lock<std::mutex> lk(_mtx);
			cv_.wait(lk, [this] {
				return stop || !tasks_.empty();
				});
			if (stop && tasks_.empty()) break;

			_task = tasks_.front();
			tasks_.pop();

		}
		_task(ran_ == 0 ? 1 : ran_);
	}
}