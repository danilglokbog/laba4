#include <iostream>
#include <iomanip>
#include "spinlock.h"
#include "mutex.h"
#include "utils.h"
#include "semaphore.h"
#include "barrier.h"
#include "spinwait.h"
#include "monitor.h"
#include "notprem.h"

using namespace std;

void printWelcome() {
    const string COLOR_CYAN = "\033[36m";
    const string COLOR_YELLOW = "\033[33m";
    const string COLOR_RESET = "\033[0m";
    
    cout << COLOR_CYAN << "╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║" << COLOR_YELLOW << "          ТЕСТИРОВАНИЕ СИНХРОНИЗАЦИОННЫХ ПРИМИТИВОВ           " << COLOR_CYAN << "║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n" << COLOR_RESET;
    cout << "\n";
}

void printSummaryTable(const vector<pair<string, long long>>& results) {
    const string COLOR_CYAN = "\033[36m";
    const string COLOR_GREEN = "\033[32m";
    const string COLOR_YELLOW = "\033[33m";
    const string COLOR_RESET = "\033[0m";
    
    cout << COLOR_CYAN << "╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║" << COLOR_YELLOW << "                   СВОДНАЯ ТАБЛИЦА РЕЗУЛЬТАТОВ                  " << COLOR_CYAN << "║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣\n" << COLOR_RESET;
    
    cout << COLOR_CYAN << "║ " << COLOR_YELLOW << "№  " << COLOR_CYAN << "│ "
         << COLOR_YELLOW << setw(25) << left << "Примитив" 
         << COLOR_CYAN << "│ "
         << COLOR_YELLOW << setw(15) << left << "Время (мс)" 
         << COLOR_CYAN << "│ "
         << COLOR_YELLOW << setw(15) << left << "Эффективность" 
         << COLOR_CYAN << "║\n";
    cout << "╠─────┼───────────────────────────┼─────────────────┼─────────────────╣\n" << COLOR_RESET;
    
    for (size_t i = 0; i < results.size(); i++) {
        const auto& [name, time] = results[i];
        
        string efficiency;
        string color;
        if (time == results[0].second) {
            efficiency = "★ Лучший ★";
            color = COLOR_GREEN;
        } else if (time < results[results.size()/2].second) {
            efficiency = "Хорошо";
            color = "\033[32m";
        } else {
            efficiency = "Удовл.";
            color = "\033[33m";
        }
        
        cout << COLOR_CYAN << "║ " << COLOR_RESET 
             << setw(2) << right << (i+1) << COLOR_CYAN << " │ "
             << COLOR_RESET << setw(25) << left << name << COLOR_CYAN << "│ "
             << COLOR_RESET << setw(15) << left << time << COLOR_CYAN << "│ "
             << color << setw(15) << left << efficiency 
             << COLOR_CYAN << "║\n" << COLOR_RESET;
    }
    
    cout << COLOR_CYAN << "╚═══════════════════════════════════════════════════════════════╝\n\n" << COLOR_RESET;
}

int main() {
    printWelcome();
    
    int threadCount, iterationCount;
    
    cout << "┌─────────────────────────────────────────────────────────────┐\n";
    cout << "│ Введите параметры тестирования:                              │\n";
    cout << "├─────────────────────────────────────────────────────────────┤\n";
    
    cout << "│ Количество потоков: ";
    cin >> threadCount;
    
    cout << "│ Количество итераций на поток: ";
    cin >> iterationCount;
    
    cout << "└─────────────────────────────────────────────────────────────┘\n\n";
    
    vector<pair<string, long long>> results;
    
    printHeader("ЗАПУСК ТЕСТОВ");
    
    vector<pair<string, void(*)(int, int)>> tests = {
        {"Mutex", testMutex},
        {"Semaphore", testSemaphore},
        {"Barrier", testBarrier},
        {"Spinlock", testSpinlock},
        {"SpinWait", testSpinwait},
        {"Monitor", testMonitor},
        {"Без синхронизации", testWithoutPremitive}
    };
    
    for (size_t i = 0; i < tests.size(); i++) {
        const auto& [name, testFunc] = tests[i];
        
        cout << "\n🔹 Тест " << (i+1) << "/" << tests.size() << ": " << name << "\n";
        cout << "   Потоков: " << threadCount << ", Итераций: " << iterationCount << "\n";
    
        
        sharedData.clear();
        auto startTime = chrono::high_resolution_clock::now();
        testFunc(threadCount, iterationCount);
        auto endTime = chrono::high_resolution_clock::now();
        auto durationMs = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

        
        results.push_back({name, durationMs});
    }
    
    sort(results.begin(), results.end(), 
         [](const auto& a, const auto& b) { return a.second < b.second; });
    
    printHeader("РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ");
    printSummaryTable(results);
    
    
    return 0;
}