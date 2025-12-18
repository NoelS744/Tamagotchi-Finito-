//inputQueue.cpp
#include "inputQueue.h"

#include <mutex>
#include <condition_variable>
#include <queue>

void inputQueue::push(int value) {
    std::lock_guard<std::mutex> lock(mtx);
    q.push(value);
    cv.notify_one();
}

int inputQueue::pop() {
    std::unique_lock<std::mutex> lock(mtx);

    cv.wait(lock, [&] { return !q.empty(); });// [] Lambda-Funktion = führt den Code aus, & per Referenz. cv.wait wartet bis q nicht leer ist

    int value = q.front();
    q.pop();
    return value;
}

bool inputQueue::tryPop(int& value) {
    std::lock_guard<std::mutex> lock(mtx);
    if (q.empty()) {
        return false; // Queue ist leer, Haupt-Thread blockiert nicht
    }

    value = q.front();
    q.pop();
    return true; // Wert wurde erfolgreich geholt
}

void inputQueue::clear() {
    std::lock_guard<std::mutex> lock(std::mutex); // Annahme: Du nutzt eine Mutex
    // Leert die Queue, solange Elemente vorhanden sind
    while (!q.empty()) {
        q.pop();
    }
}