#include <iostream>
#include <vector>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <chrono>
#include <random>
#include <string>
#include <algorithm>
#include <iomanip>
#include <fstream>

using namespace std;

struct Store {
    int id;
    string city;
    string street;
    string house;
    
    string toString() const {
        return to_string(id) + " | " + city + ", " + street + ", д." + house;
    }
};

vector<Store> stores;

string randomCity() {
    static const vector<string> cities = {
        "Москва", "Санкт-Петербург", "Новосибирск", "Екатеринбург", "Казань",
        "Нижний Новгород", "Челябинск", "Самара", "Омск", "Ростов-на-Дону"
    };
    static thread_local mt19937 rng(random_device{}());
    uniform_int_distribution<int> d(0, cities.size() - 1);
    return cities[d(rng)];
}

string randomStreet() {
    static const vector<string> streets = {
        "Ленина", "Центральная", "Советская", "Мира", "Пушкина",
        "Гагарина", "Кирова", "Садовоя", "Лесная", "Молодежная"
    };
    static thread_local mt19937 rng(random_device{}());
    uniform_int_distribution<int> d(0, streets.size() - 1);
    return streets[d(rng)];
}

void generateStores(int count) {
    stores.clear();
    stores.reserve(count);

    thread_local mt19937 rng(random_device{}());
    uniform_int_distribution<int> houseDist(1, 100);

    for (int i = 0; i < count; i++) {
        stores.push_back({
            i + 1,
            randomCity(),
            randomStreet(),
            to_string(houseDist(rng))
        });
    }
}

vector<vector<Store>> processSequential() {
    unordered_map<string, unordered_map<string, vector<Store>>> streetCityMap;

    for (const auto& store : stores) {
        streetCityMap[store.street][store.city].push_back(store);
    }

    vector<vector<Store>> result;

    for (const auto& [street, cityMap] : streetCityMap) {
        if (cityMap.size() > 1) {
            vector<Store> group;
            for (const auto& [city, cityStores] : cityMap) {
                for (const auto& store : cityStores) {
                    group.push_back(store);
                }
            }
            result.push_back(group);
        }
    }

    return result;
}

vector<vector<Store>> processParallelGlobalMutex(int threadCount) {
    int n = stores.size();
    int chunk = n / threadCount;

    unordered_map<string, unordered_map<string, vector<Store>>> streetCityMap;
    mutex globalMutex;

    auto worker = [&](int start, int end) {
        unordered_map<string, unordered_map<string, vector<Store>>> localMap;

        for (int i = start; i < end; i++) {
            localMap[stores[i].street][stores[i].city].push_back(stores[i]);
        }

        lock_guard<mutex> lock(globalMutex);
        for (const auto& [street, cityMap] : localMap) {
            for (const auto& [city, cityStores] : cityMap) {
                streetCityMap[street][city].insert(
                    streetCityMap[street][city].end(),
                    cityStores.begin(),
                    cityStores.end()
                );
            }
        }
    };

    vector<thread> threads;
    for (int t = 0; t < threadCount; t++) {
        int start = t * chunk;
        int end = (t == threadCount - 1) ? n : start + chunk;
        threads.emplace_back(worker, start, end);
    }

    for (auto& th : threads) {
        th.join();
    }

    vector<vector<Store>> result;

    for (const auto& [street, cityMap] : streetCityMap) {
        if (cityMap.size() > 1) {
            vector<Store> group;
            for (const auto& [city, cityStores] : cityMap) {
                for (const auto& store : cityStores) {
                    group.push_back(store);
                }
            }
            result.push_back(group);
        }
    }

    return result;
}

void saveToFile(const vector<vector<Store>>& streets, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи\n";
        return;
    }

    file << "ОТЧЕТ О НАЙДЕННЫХ УЛИЦАХ\n";
    file << "Всего найдено улиц: " << streets.size() << "\n\n";

    for (size_t i = 0; i < streets.size(); i++) {
        const auto& streetGroup = streets[i];
        if (streetGroup.empty()) continue;

        unordered_map<string, int> cityCount;
        for (const auto& store : streetGroup) {
            cityCount[store.city]++;
        }

        file << "[" << (i + 1) << "] УЛИЦА: \"" << streetGroup[0].street << "\"\n";
        file << "    • Присутствует в " << cityCount.size() << " городах: ";
        
        int cityNum = 0;
        for (const auto& [city, count] : cityCount) {
            file << city;
            if (++cityNum < cityCount.size()) file << ", ";
        }
        file << "\n";
        
        file << "    • Всего магазинов на этой улице: " << streetGroup.size() << "\n";
        
        file << "    • Распределение по городам:\n";
        for (const auto& [city, count] : cityCount) {
            file << "      - " << city << ": " << count << " магазин(ов)\n";
        }
        
        file << "    • Список всех магазинов:\n";
        for (const auto& store : streetGroup) {
            file << "      " << store.toString() << "\n";
        }
        
        file << "\n";
    }
    
    file.close();
}

void printExamples(const vector<vector<Store>>& streets, int examples = 3) {
    if (streets.empty()) {
        cout << "Не найдено ни одной улицы, которая бы присутствовала в разных городах.\n";
        return;
    }

    int examplesToShow = min(examples, (int)streets.size());
    
    cout << "Найдено улиц в разных городах: " << streets.size() << "\n";
    cout << "Показано примеров: " << examplesToShow << "\n";
    cout << "Полный отчет сохранен в файл 'streets_report.txt'\n\n";

    for (int i = 0; i < examplesToShow; i++) {
        const auto& streetGroup = streets[i];
        if (streetGroup.empty()) continue;

        unordered_map<string, int> cityCount;
        for (const auto& store : streetGroup) {
            cityCount[store.city]++;
        }

        cout << "[" << (i + 1) << "] УЛИЦА: \"" << streetGroup[0].street << "\"\n";
        cout << "    • Присутствует в " << cityCount.size() << " городах\n";
        cout << "    • Всего магазинов на этой улице: " << streetGroup.size() << "\n";
        
        cout << "    • Распределение по городам:\n";
        int cityShown = 0;
        for (const auto& [city, count] : cityCount) {
            if (cityShown < 2) {
                cout << "      - " << city << ": " << count << " магазин(ов)\n";
                cityShown++;
            } else {
                cout << "      - ... и еще " << (cityCount.size() - 2) << " город(ов)\n";
                break;
            }
        }
        
        cout << "    • Примеры магазинов (первые 3):\n";
        int storesShown = min(3, (int)streetGroup.size());
        for (int j = 0; j < storesShown; j++) {
            cout << "      " << streetGroup[j].toString() << "\n";
        }
        if (streetGroup.size() > 3) {
            cout << "      ... и еще " << (streetGroup.size() - 3) << " магазинов\n";
        }
        
        cout << "\n";
    }
}

int main() {
    int dataSize, threadCount;
    
    cout << "ПОИСК УЛИЦ, ПРИСУТСТВУЮЩИХ В РАЗНЫХ ГОРОДАХ\n";
    cout << "===========================================\n\n";
    
    cout << "Введите размер массива магазинов: ";
    cin >> dataSize;
    
    cout << "Введите количество потоков: ";
    cin >> threadCount;

    cout << "\nГенерация " << dataSize << " магазинов...\n";
    generateStores(dataSize);
    
    cout << "Всего магазинов сгенерировано: " << stores.size() << "\n\n";

    cout << "Однопоточная обработка...\n";
    auto start1 = chrono::high_resolution_clock::now();
    auto seqResult = processSequential();
    auto end1 = chrono::high_resolution_clock::now();
    auto seqTime = chrono::duration_cast<chrono::milliseconds>(end1 - start1).count();

    cout << "Многопоточная обработка (глобальный мьютекс, " << threadCount << " потоков)...\n";
    auto start2 = chrono::high_resolution_clock::now();
    auto parResult = processParallelGlobalMutex(threadCount);
    auto end2 = chrono::high_resolution_clock::now();
    auto parTime = chrono::duration_cast<chrono::milliseconds>(end2 - start2).count();

    cout << "\n===========================================\n";
    cout << "РЕЗУЛЬТАТЫ ПРОИЗВОДИТЕЛЬНОСТИ:\n";
    cout << "===========================================\n";
    cout << "• Время последовательной обработки: " << seqTime << " мс\n";
    cout << "• Время параллельной обработки: " << parTime << " мс\n";
    
    if (parTime > 0 && seqTime > 0) {
        double speedup = static_cast<double>(seqTime) / parTime;
        cout << "• Ускорение: " << fixed << setprecision(2) << speedup << "x\n";
    }
    
    cout << "• Найдено улиц в разных городах: " << parResult.size() << "\n";
    
    if (seqResult.size() == parResult.size()) {
        cout << "• Проверка корректности: ✓ Результаты совпадают\n";
    } else {
        cout << "• Проверка корректности: ✗ Результаты различаются!\n";
        cout << "  (однопоточный: " << seqResult.size() 
             << ", многопоточный: " << parResult.size() << ")\n";
    }

    saveToFile(parResult, "streets_report.txt");
    
    cout << "\n===========================================\n";
    cout << "ПРИМЕРЫ НАЙДЕННЫХ УЛИЦ (подробности в файле):\n";
    cout << "===========================================\n\n";
    
    printExamples(parResult, 3);

    cout << "\n===========================================\n";
    cout << "СТАТИСТИКА:\n";
    cout << "===========================================\n";
    cout << "• Всего возможных улиц в системе: 10\n";
    cout << "• Найдено пересечений: " << parResult.size() << " (" 
         << (parResult.size() * 10) << "% от всех улиц)\n";
    
    int totalStoresInResult = 0;
    for (const auto& group : parResult) {
        totalStoresInResult += group.size();
    }
    cout << "• Всего магазинов на найденных улицах: " << totalStoresInResult << "\n";
    cout << "• Среднее количество магазинов на улицу: " 
         << (parResult.empty() ? 0 : totalStoresInResult / parResult.size()) << "\n";
    cout << "• Полный отчет сохранен в файл: streets_report.txt\n";

    return 0;
}