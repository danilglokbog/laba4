#ifndef SPINLOCK_H
#define SPINLOCK_H

#include <atomic>

class Spinlock {
private:
    std::atomic_flag flag;
public:
    Spinlock();
    void lock();
    void unlock();
};

void testSpinlock(int threadCount, int iterationCount);

#endif