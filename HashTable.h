#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {
    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.size(); ++i) {
                sum += static_cast<int>(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            if (size <= 0) {
                throw std::invalid_argument("HashTable size must be positive!");
            }
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[max];
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int idx = h(key);
            TableEntry<V> target(key, value);
            if (table[idx].search(target) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[idx].insert(0, target);
            ++n;
        }

        V search(std::string key) override {
            int idx = h(key);
            TableEntry<V> target(key);
            int pos = table[idx].search(target);
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[idx].get(pos).value;
        }

        V remove(std::string key) override {
            int idx = h(key);
            TableEntry<V> target(key);
            int pos = table[idx].search(target);
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            TableEntry<V> removed = table[idx].remove(pos);
            --n;
            return removed.value;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;
            for (int i = 0; i < th.max; ++i) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }
            out << "==============" << std::endl;
            return out;
        }
};

#endif
