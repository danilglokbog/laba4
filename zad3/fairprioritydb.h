#ifndef FAIRPRIORITYDB_H
#define FAIRPRIORITYDB_H

#include <mutex>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

class FairPriorityDB {
private:
    int data = 0;
    std::mutex no_writers_mutex;
    std::mutex no_readers_mutex;
    std::mutex counter_mutex;
    int nreaders = 0;
    
public:
    int read(int reader_id) {
        no_writers_mutex.lock();       
        counter_mutex.lock();
        int prev = nreaders;
        nreaders++;
        if (prev == 0) {
            no_readers_mutex.lock();
        }
        counter_mutex.unlock();    
        no_writers_mutex.unlock();
        int value = data;
        std::this_thread::sleep_for(std::chrono::milliseconds(50 + rand() % 100));
        std::cout << "Читатель " << reader_id << " прочитал: " << value << std::endl;
        counter_mutex.lock();
        nreaders--;
        int current = nreaders;
        if (current == 0) {
            no_readers_mutex.unlock();
        }
        counter_mutex.unlock();
        return value;
    }
    
    void write(int writer_id, int value) {
        no_writers_mutex.lock();
        no_readers_mutex.lock();
        data = value;
        std::this_thread::sleep_for(std::chrono::milliseconds(100 + rand() % 200));
        std::cout << "Писатель " << writer_id << " записал: " << value << std::endl;      
        no_writers_mutex.unlock();
        no_readers_mutex.unlock();
    }
};

#endif