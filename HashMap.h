//
// Created by Sauvik on 27-08-2025.
//

#ifndef CODING_WINTERARC_HASHMAP_H
#define CODING_WINTERARC_HASHMAP_H

#include <string>
#include <vector>
using namespace std;

template <typename W>
struct Node {
    string key;
    W value;
};

// Hash table with separate chaining. The table doubles when it gets full,
// so chains stay short and lookup is O(1) on average.
// Note: adding a new key can resize the table, so don't hold on to references.
template <typename U>
class HashTable {
    private:
    vector<vector<Node<U>>> table;
    int count = 0;

    // Polynomial hash. Unsigned, because signed overflow is undefined in C++.
    int hash_val(const string &key) const {
        unsigned long long h = 0;
        for (const unsigned char c : key) h = h*37 + c;
        return h % table.size();
    }
    void resize() {
        vector<vector<Node<U>>> old(table.size()*2);
        swap(old, table);
        for (auto &chain : old) {
            for (auto &node : chain) {
                int idx = hash_val(node.key);
                table[idx].push_back(move(node));
            }
        }
    }
    public:
    HashTable() : table(16) {}
    bool contains(const string &key) const {
        for (const auto &node : table[hash_val(key)]) {
            if (node.key == key) return true;
        }
        return false;
    }
    U& operator[](const string &key) {
        for (auto &node : table[hash_val(key)]) {
            if (node.key == key) return node.value;
        }
        if (count == (int)table.size()) resize();
        count++;
        int idx = hash_val(key);
        table[idx].push_back({key, U{}});
        return table[idx].back().value;
    }
    int size() const {
        return count;
    }
};

#endif //CODING_WINTERARC_HASHMAP_H
