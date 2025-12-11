#include "utils.h"
#include "spinlock.h"
#include <thread>
#include <vector>
#include <atomic>

using namespace std;

Spinlock::Spinlock() : flag(ATOMIC_FLAG_INIT) {}

void Spinlock::lock() {
    while (flag.test_and_set(memory_order_acquire)) {}
}

void Spinlock::unlock() {
    flag.clear(memory_order_release);
}

Spinlock spinLock;

static void processSpinlock(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        spinLock.lock();
        sharedData.push_back(generateRandomChar());
        spinLock.unlock();
    }
}

void testSpinlock(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processSpinlock, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("SpinLock", durationMs);
}