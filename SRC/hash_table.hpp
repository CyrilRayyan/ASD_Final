#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "node.hpp"
#include <cstddef>
#include <string>

class HashTable {
public:
    explicit HashTable(std::size_t initial_capacity = 16);
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const std::string& key, Node* value);
    Node* find(const std::string& key) const;
    bool erase(const std::string& key);
    void clear();

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
private:
    struct Entry {
        std::string key;
        Node* value;
        Entry* next;

        Entry(const std::string& k, Node* v, Entry* nxt)
            : key(k), value(v), next(nxt) {}
    };

    Entry** buckets_;
    std::size_t capacity_;
    std::size_t size_;

    std::size_t hashKey(const std::string& key) const;
    void rehashIfNeeded();
    void resize(std::size_t new_capacity);
};

#endif