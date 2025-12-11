#include "notprem.h"
#include "utils.h"
#include <thread>

using namespace std;

static void processWithoutSync(int iterationCount) {
    for (int i = 0; i < iterationCount; i++) {
        sharedData.push_back(generateRandomChar());
    }
}

void testWithoutPremitive(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processWithoutSync, iterationCount);
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("Race without primitive", durationMs);
}