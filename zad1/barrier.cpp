#include "utils.h"
#include "barrier.h"
#include <thread>
#include <barrier>
#include <vector>
#include <mutex>

using namespace std;

static mutex barrierMutex;

static void processBarrier(int iterationCount, barrier<>& syncBarrier) {
    for (int i = 0; i < iterationCount; i++) {
        char randomChar = generateRandomChar();

        syncBarrier.arrive_and_wait();
        {
            lock_guard<mutex> lockGuard(barrierMutex);
            sharedData.push_back(randomChar);
        }
        
        syncBarrier.arrive_and_wait();
    }
}

void testBarrier(int threadCount, int iterationCount) {
    sharedData.clear();
    vector<thread> threadList;
    barrier<> syncBarrier(threadCount);

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < threadCount; i++) {
        threadList.emplace_back(processBarrier, iterationCount, ref(syncBarrier));
    }

    for (auto& currentThread : threadList) {
        currentThread.join();
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    printResult("Barrier", durationMs);
}