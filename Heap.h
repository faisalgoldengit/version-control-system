//
// Created by Sauvik on 02-09-2025.
//

#ifndef CODING_WINTERARC_HEAP_H
#define CODING_WINTERARC_HEAP_H

#include <iostream>
#include <string>
#include <vector>
#include "HashMap.h"
using namespace std;

// Max-heap of files ordered by score. Files with equal scores are ordered by
// creation, oldest first. pos stores where each file sits in the heap, so
// a file's score can be increased in O(log n).
class FileHeap {
private:
    struct Entry {
        string name;
        int score;
        int order; // 0 for the first file created, 1 for the second, ...
    };
    vector <Entry> heap;
    HashTable <int> pos;

    // The only place where two files are compared
    static bool higher(const Entry &a, const Entry &b) {
        if (a.score != b.score) return a.score > b.score;
        return a.order < b.order;
    }
    void swap_entries(const int a, const int b) {
        swap(heap[a], heap[b]);
        pos[heap[a].name] = a;
        pos[heap[b].name] = b;
    }
    void sift_up(int k) {
        while (k > 0 and higher(heap[k], heap[(k-1)/2])) {
            swap_entries(k, (k-1)/2);
            k = (k-1)/2;
        }
    }
    void sift_down(int k) {
        while (true) {
            int best = k;
            for (int child = 2*k+1; child <= 2*k+2; child++) {
                if (child < size() and higher(heap[child], heap[best])) best = child;
            }
            if (best == k) return;
            swap_entries(k, best);
            k = best;
        }
    }
    void add(const Entry &e) {
        heap.push_back(e);
        pos[e.name] = size()-1;
        sift_up(size()-1);
    }
    Entry pop() {
        swap_entries(0, size()-1);
        Entry top = heap.back();
        heap.pop_back();
        sift_down(0);
        return top;
    }
public:
    int size() const {
        return heap.size();
    }
    void push(const string &name, const int score) {
        add({name, score, size()});
    }
    // The new score must not be smaller than the old one
    void increase(const string &name, const int score) {
        int k = pos[name];
        heap[k].score = score;
        sift_up(k);
    }
    // Pops the top num files, then puts them back: O(num * log n)
    vector <string> top(const int num) {
        vector <Entry> popped;
        for (int i = 0; i < num; i++) popped.push_back(pop());
        vector <string> names;
        for (const auto &e : popped) {
            names.push_back(e.name);
            add(e);
        }
        return names;
    }
    void display(const int num) {
        if (num > size()) {
            cout << "Total number of files is less than " << num << endl;
            return;
        }
        for (const string &name : top(num)) cout << name << endl;
    }
};

#endif //CODING_WINTERARC_HEAP_H
