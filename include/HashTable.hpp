#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

#include <string>
#include <functional>
#include "LinkedList.hpp"

template <typename K, typename V>
struct HashEntry {
    K key;
    V value;
    HashEntry(const K& k, const V& v) : key(k), value(v) {}
};

template <typename K, typename V>
class HashTable {
private:
    static const int TABLE_SIZE = 101;
    LinkedList<HashEntry<K, V>> buckets[TABLE_SIZE];

    int hashFunction(const std::string& key) const {
        unsigned long hash = 5381;
        for (char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash % TABLE_SIZE;
    }

public:
    HashTable() {}

    void insert(const K& key, const V& value) {
        int index = hashFunction(key);
        // Remove existing key if present
        Node<HashEntry<K, V>>* current = buckets[index].getHead();
        while (current) {
            if (current->data.key == key) {
                current->data.value = value;
                return;
            }
            current = current->next;
        }
        buckets[index].append(HashEntry<K, V>(key, value));
    }

    bool search(const K& key, V& outValue) const {
        int index = hashFunction(key);
        Node<HashEntry<K, V>>* current = buckets[index].getHead();
        while (current) {
            if (current->data.key == key) {
                outValue = current->data.value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // CONST TRAVERSE FOR READ-ONLY VISITATION
    void traverse(std::function<void(const K&, const V&)> func) const {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            buckets[i].traverse([&func](const HashEntry<K, V>& entry) {
                func(entry.key, entry.value);
            });
        }
    }
};

#endif