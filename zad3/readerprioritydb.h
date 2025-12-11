#ifndef READERPRIORITYDB_H
#define READERPRIORITYDB_H

#include <mutex>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

class ReaderPriorityDB {
private:
    int data = 0;
    std::mutex mutex1;        
    std::mutex w_mutex;      
    int readcount = 0;
    
public:
    int read(int reader_id) {
        mutex1.lock();
        readcount++;
        if (readcount == 1) {
            w_mutex.lock();
        }
        mutex1.unlock();
        int value = data;
        std::this_thread::sleep_for(std::chrono::milliseconds(50 + rand() % 100));
        std::cout << "Читатель " << reader_id << " прочитал: " << value << std::endl;
        mutex1.lock();
        readcount--;
        if (readcount == 0) {
            w_mutex.unlock();
        }
        mutex1.unlock();
        
        return value;
    }
    void write(int writer_id, int value) {
        w_mutex.lock();
        data = value;
        std::this_thread::sleep_for(std::chrono::milliseconds(100 + rand() % 200));
        std::cout << "Писатель " << writer_id << " записал: " << value << std::endl;
        w_mutex.unlock();
    }
};

#endif