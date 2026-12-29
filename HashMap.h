//
// Created by Sauvik on 27-08-2025.
//

#ifndef CODING_WINTERARC_HASHMAP_H
#define CODING_WINTERARC_HASHMAP_H

#include <vector>
using namespace std;

template <typename T>
class HashMap {
    private:
    vector <T> versions;
    public:
    HashMap () = default;
    void push(T node) {
        versions.emplace_back(node);
    }
    T ptr(const int index) {
        return versions[index];
    }
    int size() const {
        return versions.size();
    }
};

template <typename W>
struct Node {
    string key;
    W value;
};
template <typename U>
class HashTable {
    private:
    static const int SIZE = 10000;
    vector<vector<Node<U>>> table;

    int hash_val(const string &key) {
        int hash_val = 0;
        int j = 1;
        for (const char c : key) {
            hash_val = (hash_val + c*j) % SIZE;
            j *= 37;
        }
        return abs(hash_val);
    }
    public:
    HashTable() : table(SIZE) {}
    bool contains(const string &key) {
        int idx = hash_val(key);
        for (const auto &node : table[idx]) {
            if (node.key == key) {
                return true;
            }
        }
        return false;
    }
    U& operator[](const std::string &key) {
        int idx = hash_val(key);
        for (auto &node : table[idx]) {
            if (node.key == key) {
                return node.value;
            }
        }
        table[idx].push_back({key, U{}});
        return table[idx].back().value;
    }
};

#endif //CODING_WINTERARC_HASHMAP_H