//
// Created by Sauvik on 02-09-2025.
//

#ifndef CODING_WINTERARC_HEAP_H
#define CODING_WINTERARC_HEAP_H

#include "Tree.h"
#include "HashMap.h"

using namespace std;
class recent_files {
private:
    HashTable <time_t> files;
    HashTable <int> idx;
    vector <string> heap;
    int j = 0;
public:
    recent_files() = default;
    void push(string &name, const time_t &lmt) {
        files[name] = lmt;
        heap.emplace_back(name);
        int k = j++;
        while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
            idx[heap[(k-1)/2]] = k;
            swap(heap[k], heap[(k-1)/2]);
            k = (k-1)/2;
        }
        idx[name] = k;
    }
    void inc(const string &name, const time_t &lmt) {
        files[name] = lmt;
        int k = idx[name];
        while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
            idx[heap[(k-1)/2]] = k;
            swap(heap[k], heap[(k-1)/2]);
            k = (k-1)/2;
        }
        idx[name] = k;
    }
    void display(int num) {
        if (num > j) {
            cout << "Total number of files is less than " << num << endl;
            return;
        }
        int m = num;
        while (m--) {
            cout << heap[0] << endl;
            swap(heap[0], heap[--j]);
            int k = 0;
            while ((2*k+2<j and files[heap[2*k+2]]>files[heap[k]] or (2*k+1<j and files[heap[2*k+1]]>files[heap[k]]))) {
                if (2*k+2<j and files[heap[2*k+2]]>files[heap[2*k+1]]) {
                    idx[heap[2*k+2]] = k;
                    swap(heap[k], heap[2*k+2]);
                    k = 2*k+2;
                }
                else {
                    idx[heap[2*k+1]] = k;
                    swap(heap[k], heap[2*k+1]);
                    k = 2*k+1;
                }
            }
            idx[heap[k]] = k;
        }
        while (num--) {
            int k = j++;
            while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
                idx[heap[(k-1)/2]] = k;
                swap(heap[k], heap[(k-1)/2]);
                k = (k-1)/2;
            }
            idx[heap[k]] = k;
        }
    }
};
class biggest_trees {
private:
    HashTable <int> files;
    HashTable <time_t> created;
    HashTable <int> idx;
    vector <string> heap;
    int j = 0;
public:
    biggest_trees() = default;
    void push(string &name, const time_t &ct) {
        files[name] = 1;
        created[name] = ct;
        heap.emplace_back(name);
        int k = j++;
        while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
            idx[heap[(k-1)/2]] = k;
            swap(heap[k], heap[(k-1)/2]);
            k = (k-1)/2;
        }
        while (files[heap[k]] == files[heap[(k-1)/2]] and k != 0) {
            if (created[heap[k]] < created[heap[(k-1)/2]]) {
                idx[heap[(k-1)/2]] = k;
                swap(heap[k], heap[(k-1)/2]);
                k = (k-1)/2;
            }
            else break;
        }
        idx[name] = k;
    }
    void inc(const string &name) {
        files[name]++;
        int k = idx[name];
        while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
            idx[heap[(k-1)/2]] = k;
            swap(heap[k], heap[(k-1)/2]);
            k = (k-1)/2;
        }
        while (files[heap[k]] == files[heap[(k-1)/2]] and k != 0) {
            if (created[heap[k]] < created[heap[(k-1)/2]]) {
                idx[heap[(k-1)/2]] = k;
                swap(heap[k], heap[(k-1)/2]);
                k = (k-1)/2;
            }
            else break;
        }
        idx[name] = k;
    }
    void display(int num) {
        if (num > j) {
            cout << "Total number of files is less than " << num << endl;
            return;
        }
        int m = num;
        while (m--) {
            cout << heap[0] << endl;
            swap(heap[0], heap[--j]);
            int k = 0;
            while ((2*k+2<j and files[heap[2*k+2]]>files[heap[k]] or (2*k+1<j and files[heap[2*k+1]]>files[heap[k]]))) {
                if (2*k+2<j and files[heap[2*k+2]]>files[heap[2*k+1]]) {
                    idx[heap[2*k+2]] = k;
                    swap(heap[k], heap[2*k+2]);
                    k = 2*k+2;
                }
                else {
                    idx[heap[2*k+1]] = k;
                    swap(heap[k], heap[2*k+1]);
                    k = 2*k+1;
                }
            }
            idx[heap[k]] = k;
            while ((2*k+2<j and files[heap[2*k+2]]==files[heap[k]] or (2*k+1<j and files[heap[2*k+1]]==files[heap[k]]))) {
                if (2*k+2<j and files[heap[2*k+2]]==files[heap[2*k+1]] and created[heap[2*k+2]] > created[heap[2*k+1]] and created[heap[2*k+2]] > created[heap[k]]) {
                    idx[heap[2*k+2]] = k;
                    swap(heap[k], heap[2*k+2]);
                    k = 2*k+2;
                }
                else if (created[heap[2*k+1]] > created[heap[k]]) {
                    idx[heap[2*k+1]] = k;
                    swap(heap[k], heap[2*k+1]);
                    k = 2*k+1;
                }
                else break;
            }
        }
        while (num--) {
            int k = j++;
            while (files[heap[k]] > files[heap[(k-1)/2]] and k != 0) {
                idx[heap[(k-1)/2]] = k;
                swap(heap[k], heap[(k-1)/2]);
                k = (k-1)/2;
            }
            while (files[heap[k]] == files[heap[(k-1)/2]] and k != 0) {
                if (created[heap[k]] < created[heap[(k-1)/2]]) {
                    idx[heap[(k-1)/2]] = k;
                    swap(heap[k], heap[(k-1)/2]);
                    k = (k-1)/2;
                }
                else break;
            }
            idx[heap[k]] = k;
        }
    }
};
#endif //CODING_WINTERARC_HEAP_H