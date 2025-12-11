#include "utils.h"
#include <random>
#include <iostream>
#include <iomanip>

using namespace std;

vector<char> sharedData; 

char generateRandomChar() {
    static thread_local mt19937 randomGenerator(random_device{}());
    uniform_int_distribution<int> distribution(33, 126);
    return static_cast<char>(distribution(randomGenerator));
}

void printSeparator() {
    cout << "═══════════════════════════════════════════════════════════════════════\n";
}

void printHeader(const string& title) {
    printSeparator();
    cout << "║ " << setw(60) << left << title << "║\n";
    printSeparator();
}

void printResult(const string& testName, const long long& timeInMs) {
    const string COLOR_RESET = "\033[0m";
    const string COLOR_GREEN = "\033[32m";
    const string COLOR_YELLOW = "\033[33m";
    const string COLOR_BLUE = "\033[34m";
    const string COLOR_CYAN = "\033[36m";
    
    cout << COLOR_CYAN << "┌─────────────────────────────────────────────────────────────┐\n";
    cout << "│ " << COLOR_YELLOW << setw(45) << left << testName << COLOR_CYAN << " │\n";
    cout << "├─────────────────────────────────────────────────────────────┤\n" << COLOR_RESET;
    
    if (!sharedData.empty()) {
        cout << "│ " << COLOR_GREEN << "Сгенерировано символов: " 
             << setw(30) << left << sharedData.size() << COLOR_RESET << " │\n";
        
        cout << "│ " << COLOR_BLUE << "Первые 15 символов: ";
        int charLimit = min(15, (int)sharedData.size());
        for (int i = 0; i < charLimit; i++) {
            cout << sharedData[i];
            if (i < charLimit - 1) cout << " ";
        }
        
        if (sharedData.size() > 15) {
            cout << " ... (+" << sharedData.size() - 15 << ")";
        }
        cout << COLOR_RESET;
        cout << setw(30 - charLimit * 2) << "" << " │\n";
    }

    string performance;
    string performanceColor;
    if (timeInMs < 50) {
        performance = "Отличная";
        performanceColor = "\033[32m"; 
    } else if (timeInMs < 100) {
        performance = "Хорошая";
        performanceColor = "\033[33m";
    } else {
        performance = "Медленная";
        performanceColor = "\033[31m"; 
    }
    
    cout << "│ " << COLOR_BLUE << "Время выполнения: " << COLOR_RESET
         << setw(20) << left << timeInMs << " мс "
         << performanceColor << "[" << performance << "]" << COLOR_RESET 
         << setw(10) << "" << " │\n";
    
    cout << COLOR_CYAN << "└─────────────────────────────────────────────────────────────┘\n\n" << COLOR_RESET;
}