//
// Created by Sauvik on 27-08-2025.
//

#ifndef CODING_WINTERARC_TREE_H
#define CODING_WINTERARC_TREE_H

#include <iostream>
#include <ctime>
#include <iomanip>
#include "HashMap.h"
using namespace std;
class TreeNode {
    private:
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;
    TreeNode* parent;
    vector <TreeNode*> children;
    public:
    TreeNode(TreeNode* p, const string &c, const int &v) {
        version_id = v;
        created_timestamp = time(nullptr);
        snapshot_timestamp = -1;
        parent = p;
        content = c;
        message = "";
    }
    void insert(TreeNode* &av, const string &c, int &v) {
        if (av->snapshot_timestamp == -1) {
            av->content += c;
        }
        else {
            TreeNode* nn = new TreeNode(av, av->content + c, v++);
            av->children.emplace_back(nn);
            av = nn;
        }
    }
    void update(TreeNode* &av, const string &c, int &v) {
        if (av->snapshot_timestamp == -1) {
            av->content = c;
        }
        else {
            TreeNode* nn = new TreeNode(av, c, v++);
            av->children.emplace_back(nn);
            av = nn;
        }
    }
    void snapshot(TreeNode* av, const string &m) {
        if (av->snapshot_timestamp == -1) {
            av->message = m;
            av->snapshot_timestamp = time(nullptr);
            if (av->parent != nullptr) cout << "Snapshot successful" << endl;
        }
        else cout << "Active version is already a snapshot" << endl;
    }
    void history(TreeNode* av) {
        TreeNode* current = av;
        if (av->snapshot_timestamp == -1) current = current->parent;
        while (current != nullptr) {
            cout << current->version_id << " ";
            cout << put_time(localtime(&current->snapshot_timestamp),"%c") << " ";
            cout << current->message << endl;
            current = current->parent;
        }
    }
    string get_content() {
        return content;
    }
    TreeNode* get_parent() {
        return parent;
    }
    time_t get_created_timestamp() {
        return created_timestamp;
    }
};

#endif //CODING_WINTERARC_TREE_H