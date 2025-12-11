#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <random>
#include "database.h"
#include "menu.h"

using namespace std;
using namespace chrono;

void readerThread(Database& db, int id, int operations) {
    random_device rd;
    mt19937 gen(rd());
    
    for (int i = 0; i < operations; i++) {
        db.read(id);
        this_thread::sleep_for(milliseconds(gen() % 150));
    }
}

void writerThread(Database& db, int id, int operations) {
    random_device rd;
    mt19937 gen(rd());
    
    for (int i = 0; i < operations; i++) {
        int value = gen() % 1000;
        db.write(id, value);
        this_thread::sleep_for(milliseconds(gen() % 200));
    }
}

int main() {
    srand(time(nullptr));
    Priority priority = choosePriority();
    int num_readers, num_writers;
    int read_ops, write_ops;
    cout << "\n=== ПАРАМЕТРЫ СИМУЛЯЦИИ ===" << endl;
    cout << "Введите количество читателей: ";
    cin >> num_readers;
    cout << "Введите количество операций чтения на читателя: ";
    cin >> read_ops;  
    cout << "Введите количество писателей: ";
    cin >> num_writers;
    cout << "Введите количество операций записи на писателя: ";
    cin >> write_ops;
    Database db(priority);
    vector<thread> readers;
    vector<thread> writers;
    auto start_time = high_resolution_clock::now();
    cout << "\n=== НАЧАЛО РАБОТЫ ===" << endl;
    for (int i = 0; i < num_readers; i++) {
        readers.emplace_back(readerThread, ref(db), i + 1, read_ops);
    }
    for (int i = 0; i < num_writers; i++) {
        writers.emplace_back(writerThread, ref(db), i + 1, write_ops);
    }
    for (auto& t : readers) {
        t.join();
    }
    for (auto& t : writers) {
        t.join();
    }
    auto end_time = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end_time - start_time);
    cout << "\n=== РЕЗУЛЬТАТЫ ===" << endl;
    cout << "Стратегия: " << db.getPriorityName() << endl;
    cout << "Количество читателей: " << num_readers << endl;
    cout << "Количество писателей: " << num_writers << endl;
    cout << "Операций чтения на читателя: " << read_ops << endl;
    cout << "Операций записи на писателя: " << write_ops << endl;
    cout << "------------------------" << endl;
    db.printStats();
    cout << "Общее время выполнения: " << duration.count() << " мс" << endl;
    cout << "==========================" << endl;
    
    return 0;
}