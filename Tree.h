//
// Created by Sauvik on 27-08-2025.
//

#ifndef CODING_WINTERARC_TREE_H
#define CODING_WINTERARC_TREE_H

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
using namespace std;

// One version of a file. Nodes are owned (and freed) by the VersionList in File,
// so the parent/children pointers here are only links.
class TreeNode {
    private:
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp; // -1 means this version is not a snapshot yet
    TreeNode* parent;
    vector <TreeNode*> children;
    public:
    TreeNode(TreeNode* p, const string &c, const int v) {
        version_id = v;
        created_timestamp = time(nullptr);
        snapshot_timestamp = -1;
        parent = p;
        content = c;
        if (p != nullptr) p->children.push_back(this);
    }
    bool is_snapshot() const {
        return snapshot_timestamp != -1;
    }
    void set_content(const string &c) {
        content = c;
    }
    void snapshot(const string &m) {
        message = m;
        snapshot_timestamp = time(nullptr);
    }
    // Prints all snapshots on the path from this version up to the root
    void history() const {
        const TreeNode* current = this;
        while (current != nullptr) {
            if (current->is_snapshot()) {
                cout << current->version_id << " ";
                cout << put_time(localtime(&current->snapshot_timestamp),"%c") << " ";
                cout << current->message << endl;
            }
            current = current->parent;
        }
    }
    string get_content() const {
        return content;
    }
    TreeNode* get_parent() const {
        return parent;
    }
    int get_version_id() const {
        return version_id;
    }
};

#endif //CODING_WINTERARC_TREE_H
