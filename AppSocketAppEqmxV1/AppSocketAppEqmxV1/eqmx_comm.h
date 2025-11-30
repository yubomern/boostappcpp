#pragma once
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <string>
#include <unordered_map>
#include <map>
#include <functional>
#include <chrono>
#include <atomic>

// --- Command structure (one row from App_cmd_axpro) ---
struct Cmd {
    int id_db = 0; // DB row id
    int code = 0; // command code (e.g. 1310)
    int idDevice = 0; // IDCodeAppariel
    int idClient = 0; // IDClient
    int arg = 0; // generic arg (e.g. partition id)
    std::string payload; // optional extra data
};

// --- Thread-safe queue using condition variable ---
template<typename T>
class SafeQueue {
public:
    void push(T item) {
        std::lock_guard<std::mutex> lk(mutex_);
        queue_.push_back(std::move(item));
        cv_.notify_one();
    }

    // wait + pop
    bool wait_and_pop(T& out) {
        std::unique_lock<std::mutex> lk(mutex_);
        cv_.wait(lk, [this] { return !queue_.empty() || stop_; });
        if (queue_.empty()) return false; // possibly stopped
        out = std::move(queue_.front());
        queue_.pop_front();
        return true;
    }

    void stop() {
        {
            std::lock_guard<std::mutex> lk(mutex_);
            stop_ = true;
        }
        cv_.notify_all();
    }

    bool empty() {
        std::lock_guard<std::mutex> lk(mutex_);
        return queue_.empty();
    }

private:
    std::deque<T> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stop_ = false;
};

// --- Example command handlers: replace these with your real implementations ---
// Each handler receives the full Cmd so it can access idDevice, idClient, arg, etc.

void handler_getAllPartitions(const Cmd& c) {
    std::cout << "[handler_getAllPartitions] Called (code=" << c.code << ") from device="
        << c.idDevice << " client=" << c.idClient << "\n";
    // call your real function here
}

void handler_disarmPartition(const Cmd& c) {
    std::cout << "[handler_disarmPartition] Disarming partition id=" << c.arg
        << " (device=" << c.idDevice << ", client=" << c.idClient << ")\n";
    // Example: call your function: ResponseStatus res = setPartitionDisabled(c.arg); etc.
}

void handler_armAway(const Cmd& c) {
    std::cout << "[handler_armAway] Arming away for partition id=" << c.arg << "\n";
    // real function here
}

void handler_unknown(const Cmd& c) {
    std::cout << "[handler_unknown] Unknown command code: " << c.code << "\n";
}

// --- Consumer thread: pops commands and dispatches to handlers via cmdMap ---
void consumer(SafeQueue<Cmd>& q,
    std::map<int, std::function<void(const Cmd&)> >& cmdMap,
    std::atomic<bool>& running)
{
    while (running.load()) {
        Cmd cmd;
        if (!q.wait_and_pop(cmd)) {
            // queue was stopped and empty
            break;
        }
        // find handler
        auto it = cmdMap.find(cmd.code);
        if (it != cmdMap.end()) {
            try {
                it->second(cmd); // call the handler
            }
            catch (const std::exception& ex) {
                std::cerr << "Exception in handler for code " << cmd.code << ": " << ex.what() << "\n";
            }
            catch (...) {
                std::cerr << "Unknown exception in handler for code " << cmd.code << "\n";
            }
        }
        else {
            handler_unknown(cmd);
        }
    }
    std::cout << "Consumer exiting\n";
}

// --- Producer thread: simulates reading from DB table App_cmd_axpro and pushing commands ---
void producer(SafeQueue<Cmd>& q) {
    // Simulate a small delay (like polling DB or receiving a message)
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Example DB row based on user input:
    // IDCodeAppariel = Q04555581 (we'll put numeric placeholder), IDClient = 99999990, arg = 1310, IDPARTITION = 3
    // But in the command mapping you described, arg is actually the command code (1310),
    // and IDPARTITION = 3 is the partition to act upon. We'll push that as Cmd.
    Cmd c1;
    c1.id_db = 1;
    c1.code = 1310; // code = 1310 -> disarmPartition in your table
    c1.idDevice = 40555581; // numeric representation of Q04555581
    c1.idClient = 99999990;
    c1.arg = 3; // IDPARTITION = 3
    c1.payload = "From App_cmd_axpro sample row";

    std::cout << "Producer: pushing command code=" << c1.code << " partition=" << c1.arg << "\n";
    q.push(std::move(c1));

    // Push more commands as demonstration:
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    Cmd c2;
    c2.id_db = 2;
    c2.code = 1301; // example: armAwayPartition
    c2.idDevice = 40555581;
    c2.idClient = 99999990;
    c2.arg = 2; // partition 2
    q.push(std::move(c2));

    // After pushing demo commands, finish (in real app, this may loop or watch DB continuously)
    std::cout << "Producer done\n";
}

int maiappn() {
    SafeQueue<Cmd> queue;
    std::atomic<bool> running{ true };

    // Build the command dispatch map
    // Use the command codes from your table (e.g. 1310 -> disarmPartition)
    std::map<int, std::function<void(const Cmd&)> > cmdMap;

    // Register handlers (replace with calls to your real functions)
    cmdMap[1000] = handler_getAllPartitions; // getAllPartitionParam
    cmdMap[1310] = handler_disarmPartition; // disarmPartition
    cmdMap[1301] = handler_armAway; // armAwayPartition
    // ... register other codes similarly

    // consumer thread
    std::thread consumerThread(consumer, std::ref(queue), std::ref(cmdMap), std::ref(running));

    // producer thread
    std::thread producerThread(producer, std::ref(queue));

    // wait for producer to finish
    producerThread.join();

    // give some time to consumer to process
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // stop consumer and exit
    running = false;
    queue.stop();
    consumerThread.join();

    std::cout << "Main exiting\n";
    return 0;
}



void handler_disarmPartition(const Cmd& c);
   // auto res = disarmPartition(c.arg, c.idDevice, c.idClient);
    // handle res (log, send response, update DB row status etc.)
