#include "semaphore.h"
#include "utils.h"
#include <thread>
#include <vector>
#include <semaphore>

using namespace std;

counting_semaphore<3> globalSemaphore(1);

static void processSemaphore(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        globalSemaphore.acquire();
        sharedData.push_back(generateRandomChar());
        globalSemaphore.release();
    }
}

void testSemaphore(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processSemaphore, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("Semaphore", durationMs);
}