#include "hash_table.hpp"

HashTable::HashTable(std::size_t initial_capacity)
    : buckets_(nullptr),
      capacity_(initial_capacity < 4 ? 4 : initial_capacity),
      size_(0) {
    buckets_ = new Entry*[capacity_];
    for (std::size_t i = 0; i < capacity_; ++i) {
        buckets_[i] = nullptr;
    }
}

HashTable::~HashTable() {
    clear();
    delete[] buckets_;
    buckets_ = nullptr;
}

std::size_t HashTable::hashKey(const std::string& key) const {
    //fnv
    const std::size_t fnv_offset = 14695981039346656037ULL;
    const std::size_t fnv_prime = 1099511628211ULL;
    std::size_t hash = fnv_offset;
    for (unsigned char ch : key){
        hash ^= static_cast<std::size_t>(ch);
        hash *= fnv_prime;
    }
return hash % capacity_;
}

void HashTable::rehashIfNeeded() {
    // Load factor > 0.75 -> gandakan kapasitas
    if ((size_ + 1) * 4 > capacity_ * 3) {
        resize(capacity_ * 2);
    }
}

void HashTable::resize(std::size_t new_capacity) {
    if (new_capacity < 4) new_capacity = 4;

    Entry** old_buckets = buckets_;
    std::size_t old_capacity = capacity_;

    buckets_ = new Entry*[new_capacity];
    capacity_ = new_capacity;
    size_ = 0;

for (std::size_t i = 0; i < old_capacity; ++i) {
        Entry* curr = old_buckets[i];
        while (curr != nullptr) {
            Entry* next = curr->next;
            std::size_t idx = hashKey(curr->key);
            curr->next = buckets_[idx];
            buckets_[idx] = curr;
            ++size_;
            curr = next;
        }
    }

    delete[] old_buckets;
}

bool HashTable::insert(const std::string& key, Node* value) {
    if (key.empty() || value == nullptr) {
        return false;
    }

    rehashIfNeeded();
    std::size_t idx = hashKey(key);

    Entry* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            curr->value = value;
            return true;
        }
        curr = curr->next;
    }

buckets_[idx] = new Entry(key, value, buckets_[idx]);
    ++size_;
    return true;
}

Node* HashTable::find(const std::string& key) const {
    if (key.empty()) return nullptr;
    std::size_t idx = hashKey(key);
    Entry* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            return curr->value;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool HashTable::erase(const std::string& key) {
    if (key.empty()) return false;
    std::size_t idx = hashKey(key);
    Entry* curr = buckets_[idx];
    Entry* prev = nullptr;

    while (curr != nullptr) {
        if (curr->key == key) {
            if (prev == nullptr) {
                buckets_[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            --size_;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void HashTable::clear() {
    if (!buckets_) return;
    for (std::size_t i = 0; i < capacity_; ++i) {
        Entry* curr = buckets_[i];
        while (curr != nullptr) {
            Entry* next = curr->next;
            delete curr;
            curr = next;
        }
        buckets_[i] = nullptr;
    }
    size_ = 0;
}