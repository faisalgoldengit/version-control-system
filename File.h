//
// Created by Sauvik on 06-09-2025.
//

#ifndef CODING_WINTERARC_FILE_H
#define CODING_WINTERARC_FILE_H

#include <memory>
#include "Tree.h"

class File {
    private:
    // versions[i] is the version with ID i. IDs are 0,1,2,... so a plain array
    // gives O(1) lookup. unique_ptr frees the nodes when the file is destroyed.
    vector <unique_ptr<TreeNode>> versions;
    TreeNode* av = nullptr; // active version

    void add_version(TreeNode* parent, const string &c) {
        versions.push_back(make_unique<TreeNode>(parent, c, no_of_vers()));
        av = versions.back().get();
    }
    public:
    void create() { // Root version is an empty snapshot
        add_version(nullptr, "");
        av->snapshot("");
    }
    // Snapshots can't be changed, so editing one creates a child version
    void update(const string &c) {
        if (av->is_snapshot()) add_version(av, c);
        else av->set_content(c);
    }
    void insert(const string &c) {
        update(av->get_content() + c);
    }
    void snapshot(const string &m) {
        if (av->is_snapshot()) cout << "Active version is already a snapshot" << endl;
        else {
            av->snapshot(m);
            cout << "Snapshot successful" << endl;
        }
    }
    void rollback_to_parent() {
        if (av->get_parent() == nullptr) cout << "Cannot rollback from root version" << endl;
        else {
            av = av->get_parent();
            cout << "Rolled back successfully" << endl;
        }
    }
    void rollback(const int vi) {
        if (vi < 0 or vi >= no_of_vers()) cout << "Version " << vi << " does not exist" << endl;
        else {
            av = versions[vi].get();
            cout << "Rolled back successfully" << endl;
        }
    }
    void history() const {
        av->history();
    }
    string read() const {
        return av->get_content();
    }
    int active_version() const {
        return av->get_version_id();
    }
    int no_of_vers() const {
        return versions.size();
    }
};

#endif //CODING_WINTERARC_FILE_H
