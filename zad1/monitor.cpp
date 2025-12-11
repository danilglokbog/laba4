#include "monitor.h"
#include "utils.h"  
#include <thread>
#include <vector>    

using namespace std;

Monitor::Monitor() : isLocked(false) {}

void Monitor::acquire() {
    unique_lock<mutex> lockGuard(mutexVar);
    conditionVar.wait(lockGuard, [this]() { return !isLocked; });
    isLocked = true;
}

void Monitor::release() {
    {
        lock_guard<mutex> lockGuard(mutexVar);
        isLocked = false;
    }
    conditionVar.notify_one();
}

static Monitor globalMonitor;

static void processMonitor(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        globalMonitor.acquire();
        sharedData.push_back(generateRandomChar());
        globalMonitor.release();
    }
}

void testMonitor(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processMonitor, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("Monitor", durationMs);
}