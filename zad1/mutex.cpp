#include "mutex.h"
#include "utils.h"
#include <thread>
#include <vector>
#include <mutex>

using namespace std;

static mutex globalMutex;

static void processMutex(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        lock_guard<mutex> lockGuard(globalMutex);
        sharedData.push_back(generateRandomChar());
    }
}

void testMutex(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processMutex, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("Mutex", durationMs);
}