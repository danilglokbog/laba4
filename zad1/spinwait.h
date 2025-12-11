#ifndef SPINWAIT_H
#define SPINWAIT_H

#include <atomic>

class Spinwait {
private:
    std::atomic_flag flag;
    static const int maxSpinCount = 1000;
public:
    Spinwait();
    void lock();
    void unlock();
};

void testSpinwait(int threadCount, int iterationCount);

#endif