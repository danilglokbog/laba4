#ifndef DATABASE_H
#define DATABASE_H

#include "priority.h"
#include "readerprioritydb.h"
#include "writerprioritydb.h"
#include "fairprioritydb.h"
#include <atomic>
#include <string>

class Database {
private:
    Priority priority;
    ReaderPriorityDB rp_db;
    WriterPriorityDB wp_db;
    FairPriorityDB fp_db;
    std::atomic<int> total_reads{0};
    std::atomic<int> total_writes{0};
    
public:
    Database(Priority p) : priority(p) {}
    int read(int reader_id) {
        int value = 0;
        switch (priority) {
            case Priority::READERS:
                value = rp_db.read(reader_id);
                break;
            case Priority::WRITERS:
                value = wp_db.read(reader_id);
                break;
            case Priority::FAIR:
                value = fp_db.read(reader_id);
                break;
        }
        total_reads++;
        return value;
    }
    void write(int writer_id, int value) {
        switch (priority) {
            case Priority::READERS:
                rp_db.write(writer_id, value);
                break;
            case Priority::WRITERS:
                wp_db.write(writer_id, value);
                break;
            case Priority::FAIR:
                fp_db.write(writer_id, value);
                break;
        }
        total_writes++;
    }
    void printStats() {
        std::cout << "Всего прочтений: " << total_reads << std::endl;
        std::cout << "Всего записей: " << total_writes << std::endl;
    }
    std::string getPriorityName() const {
        switch (priority) {
            case Priority::READERS: return "Приоритет читателей";
            case Priority::WRITERS: return "Приоритет писателей";
            case Priority::FAIR: return "Честное распределение";
            default: return "Неизвестно";
        }
    }
};

#endif