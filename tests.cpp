// Run with: g++ -std=c++17 -o tests tests.cpp && ./tests
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <random>
#include "File.h"
#include "HashMap.h"
#include "Heap.h"

void test_versions() {
    File f;
    f.create();
    assert(f.read().empty() and f.active_version() == 0);
    f.insert("one");              // root is a snapshot, so this makes version 1
    f.insert("+");                // version 1 is not a snapshot, so it is edited in place
    assert(f.read() == "one+" and f.no_of_vers() == 2);
    f.snapshot("s1");
    f.insert("two");              // version 2, child of 1
    f.rollback(1);
    f.update("other");            // version 3, a second child of 1
    assert(f.read() == "other" and f.active_version() == 3);
    f.rollback(2);                // the old branch is still there
    assert(f.read() == "one+two");
    f.rollback(99);               // no such version: nothing changes
    assert(f.active_version() == 2);
    f.rollback_to_parent();
    f.rollback_to_parent();
    f.rollback_to_parent();       // already at the root: nothing changes
    assert(f.active_version() == 0);
}

void test_hash_table() {
    HashTable <int> h;
    for (int i = 0; i < 5000; i++) h["a_long_file_name_" + to_string(i)] = i; // resizes many times
    assert(h.size() == 5000);
    for (int i = 0; i < 5000; i++) {
        assert(h.contains("a_long_file_name_" + to_string(i)));
        assert(h["a_long_file_name_" + to_string(i)] == i);
    }
    assert(!h.contains("missing"));
}

// Does random operations and compares the heap with a plain sorted list
void test_heap() {
    for (int seed = 0; seed < 2000; seed++) {
        mt19937 rng(seed);
        FileHeap heap;
        vector <pair<int,int>> expected; // {-score, creation order}
        for (int step = 0; step < 60; step++) {
            int op = rng()%4, n = expected.size();
            if (n == 0 or op == 0) {
                heap.push(to_string(n), 1);
                expected.push_back({-1, n});
            }
            else if (op < 3) {
                int i = rng()%n;
                expected[i].first--;
                heap.increase(to_string(i), -expected[i].first);
            }
            else {
                int k = 1 + rng()%n;
                auto sorted = expected;
                sort(sorted.begin(), sorted.end());
                auto top = heap.top(k);
                for (int i = 0; i < k; i++) assert(top[i] == to_string(sorted[i].second));
            }
        }
    }
}

int main() {
    test_versions();
    test_hash_table();
    test_heap();
    cout << "All tests passed" << endl;
}
