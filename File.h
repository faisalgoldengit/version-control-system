//
// Created by Sauvik on 06-09-2025.
//

#ifndef CODING_WINTERARC_FILE_H
#define CODING_WINTERARC_FILE_H

#include "Tree.h"
#include "HashMap.h"
#include "Heap.h"

class File {
    private:
    string filename;
    TreeNode* av;
    int v = 0;
    HashMap <TreeNode*> hm;
    time_t last_modified_time = 0;
    public:
    File() = default;
    void create(const string &fn) { // Create
        filename = fn;
        av = new TreeNode(nullptr,"",v++);
        hm.push(av);
        last_modified_time = time(nullptr);
        av->snapshot(av,"");
    }
    void insert_modify(const string &c) {
        int k = v;
        av->insert(av,c,v);
        last_modified_time = time(nullptr);
        if (k != v) hm.push(av);
    }
    void update_modify(const string &c) {
        int k = v;
        av->update(av,c,v);
        last_modified_time = time(nullptr);
        if (k != v) hm.push(av);
    }
    void snapshot_modify(const string &m) const {
        av->snapshot(av,m);
    }
    void rollback(const int vi) {
        if (vi == -1) {
            if (av->get_parent() == nullptr) cout << "Cannot rollback from root version" << endl;
            else {
                av = av->get_parent();
                cout << "Rolled back successfully" << endl;
            }
        }
        else {
            av = hm.ptr(vi);
            cout << "Rolled back successfully" << endl;
        }
    }
    void history_modify() const {
        av->history(av);
    }
    string read() const {
        return av->get_content();
    }
    TreeNode* get_av() const {
        return av;
    }
    time_t lmt() const {
        return last_modified_time;
    }
    int no_of_vers() const {
        return hm.size();
    }
};
#endif //CODING_WINTERARC_FILE_H