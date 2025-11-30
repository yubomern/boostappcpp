#pragma once


#include "Include.h"


template  <typename T>

class ThreadAppSafe {


private  :

	mutable std::mutex _mtx;
	std::queue<T> queue_;
	std::condition_variable cv_;

public : 


	void push(T t) {

		std::lock_guard<std::mutex> lk(mtx_);
		queue_.push(std::move(t));
		cv_.notify_one();

	}

	T wait_and_pop() {

		std::unique_lock <std::mutex> lk(mtx_);
		cv_.wait(lk, [this]() {
			return !queue_.empty();
			});
		T value = queue_.front();
		queue_.pop();
		return value;
	}

	bool  try_pop(T &value) {
		std::lock_guard <std::mutex> lk(_mtx);
		if (queue_.empty()) return false;
		value = queue_.front();
		queue_.pop();
		return true;
	}
	bool  empty() const { return queue_.empty(); }
};