#include "utils.h"
#include "spinwait.h"
#include <thread>
#include <vector>
#include <atomic>

using namespace std;

Spinwait::Spinwait() : flag(ATOMIC_FLAG_INIT) {}

void Spinwait::lock() {
    int spinCounter = 0;
    while (spinCounter < maxSpinCount) {
        if (!flag.test_and_set(memory_order_acquire)) {
            return;
        }
        ++spinCounter;
    }
    
    while (flag.test_and_set(memory_order_acquire)) {
        this_thread::yield();
    }
}

void Spinwait::unlock() {
    flag.clear(memory_order_release);
}

Spinwait spinWait;

static void processSpinwait(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        spinWait.lock();
        sharedData.push_back(generateRandomChar());
        spinWait.unlock();
    }
}

void testSpinwait(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processSpinwait, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("SpinWait", durationMs);
}