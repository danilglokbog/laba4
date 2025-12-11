#ifndef WRITERPRIORITYDB_H
#define WRITERPRIORITYDB_H

#include <mutex>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

class WriterPriorityDB {
private:
    int data = 0;
    std::mutex mutex1;       
    std::mutex mutex2;        
    std::mutex w_mutex;       
    std::mutex r_mutex;       
    int readcount = 0;
    int writecount = 0;
    
public:
    int read(int reader_id) {
        r_mutex.lock();
        mutex1.lock();
        readcount++;
        if (readcount == 1) {
            w_mutex.lock();
        }
        mutex1.unlock();
        r_mutex.unlock();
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
        mutex2.lock();
        writecount++;
        if (writecount == 1) {
            r_mutex.lock();
        }
        mutex2.unlock();
        w_mutex.lock();
        data = value;
        std::this_thread::sleep_for(std::chrono::milliseconds(100 + rand() % 200));
        std::cout << "Писатель " << writer_id << " записал: " << value << std::endl;
        w_mutex.unlock();       
        mutex2.lock();
        writecount--;
        if (writecount == 0) {
            r_mutex.unlock();
        }
        mutex2.unlock();
    }
};

#endif