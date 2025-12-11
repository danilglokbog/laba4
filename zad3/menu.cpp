#include "menu.h"
using namespace std;
Priority choosePriority() {
    int choice;
    cout << "\n=== ВЫБОР СТРАТЕГИИ ===" << endl;
    cout << "1. Приоритет читателей" << endl;
    cout << "   - Читатели имеют беспрепятственный доступ" << endl;
    cout << "   - Писатели ждут, пока все читатели завершат" << endl;
    cout << endl;
    
    cout << "2. Приоритет писателей" << endl;
    cout << "   - Как появился писатель, новых читателей не пускать" << endl;
    cout << "   - Писатель имеет высший приоритет" << endl;
    cout << endl;
    
    cout << "3. Честное распределение (FIFO)" << endl;
    cout << "   - Все запросы обслуживаются в порядке поступления" << endl;
    cout << "   - Ни один поток не ждет слишком долго" << endl;
    cout << endl;
    
    cout << "Ваш выбор (1-3): ";
    cin >> choice;
    
    switch (choice) {
        case 1: return Priority::READERS;
        case 2: return Priority::WRITERS;
        case 3: return Priority::FAIR;
        default:
            cout << "Неверный выбор, используется приоритет читателей" << endl;
            return Priority::READERS;
    }
}