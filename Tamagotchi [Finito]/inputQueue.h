//inputQueue.h
#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

class inputQueue {
public:
    void push(int value);
    int pop();

    bool tryPop(int& value);
    void clear();
private:
    std::queue<int> q; //um int werte zu queuen
    std::mutex mtx; //mutex zum schützen der queue
    std::condition_variable cv; //damit threads effizient warten
};