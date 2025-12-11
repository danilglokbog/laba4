#ifndef MONITOR_H
#define MONITOR_H

#include <mutex>
#include <condition_variable>

class Monitor {
private:
    std::mutex mutexVar;
    std::condition_variable conditionVar;
    bool isLocked;
public:
    Monitor();
    void acquire();
    void release();
};

void testMonitor(int threadCount, int iterationCount);

#endif