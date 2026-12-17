#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "../../Practica_1/PRA_2627_P1/ListLinked.h" // Adapta esta ruta a tu repositorio

template <typename V>
class HashTable : public Dict<V> {
private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;

    int h(std::string key) const {
        int sum = 0;
        for (size_t i = 0; i < key.size(); ++i) {
            sum += static_cast<int>(static_cast<unsigned char>(key.at(i)));
        }
        return sum % max;
    }

public:
    HashTable(int size) : n(0), max(size) {
        if (max <= 0) {
            throw std::runtime_error("HashTable capacity must be positive");
        }
        table = new ListLinked<TableEntry<V>>[max];
    }

    ~HashTable() {
        delete[] table;
    }

    int capacity() const {
        return max;
    }

    int entries() const override {
        return n;
    }

    V operator[](std::string key) {
        return search(key);
    }

    V search(std::string key) const override {
        int bucket = h(key);
        TableEntry<V> target(key);
        int pos = table[bucket].search(target);
        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found");
        }
        return table[bucket].get(pos).value;
    }

    void insert(std::string key, V value) override {
        int bucket = h(key);
        TableEntry<V> entry(key, value);
        if (table[bucket].search(entry) != -1) {
            throw std::runtime_error("Key '" + key + "' already exists");
        }
        table[bucket].prepend(entry);
        ++n;
    }

    V remove(std::string key) override {
        int bucket = h(key);
        TableEntry<V> target(key);
        int pos = table[bucket].search(target);
        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found");
        }
        TableEntry<V> removed = table[bucket].remove(pos);
        --n;
        return removed.value;
    }

    friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
        for (int i = 0; i < th.max; ++i) {
            out << "  Bucket " << i << ": " << th.table[i] << "\n";
        }
        return out;
    }
};

#endif
