//
// Created by Sauvik on 06-09-2025.
//
#include "File.h"
#include "HashMap.h"
#include "Heap.h"

// Reads a non-negative integer. Returns false if s is not one (or is too big for int)
bool to_number(const string &s, int &num) {
    if (s.empty() or s.size() > 9) return false;
    for (const char c : s)
        if (c < '0' or c > '9') return false;
    num = stoi(s);
    return true;
}
string get_lower(string in) {
    for (auto &c : in)
        if (c >= 'A' and c <= 'Z') c += 'a' - 'A';
    return in;
}
// Puts the first word of inp in word and returns everything after the space
string split(string &word, const string &inp) {
    size_t space = inp.find(' ');
    word = inp.substr(0, space);
    if (space == string::npos) return "";
    return inp.substr(space+1);
}

int main() {
    HashTable <File> files;
    FileHeap recent;  // score = number of the last edit
    FileHeap biggest; // score = number of versions
    int edits = 0;    // time() only has 1 second precision, so edits are counted instead

    string input;
    while (getline(cin, input)) {
        // <command> <name> <rest>
        string command, name;
        string rest = split(name, split(command, input));
        command = get_lower(command);
        int num;

        if (command == "exit" and name.empty() and rest.empty()) break;

        if (command == "recent_files" or command == "biggest_trees") {
            if (!rest.empty() or !to_number(name, num)) cout << "Invalid Input Format" << endl;
            else if (command == "recent_files") recent.display(num);
            else biggest.display(num);
        }
        else if (command == "create") {
            if (name.empty() or !rest.empty()) cout << "Invalid Input Format" << endl;
            else if (files.contains(name)) cout << "File Already Exists" << endl;
            else {
                files[name].create();
                recent.push(name, ++edits);
                biggest.push(name, 1);
                cout << "File created successfully" << endl;
            }
        }
        else if (command == "read" or command == "insert" or command == "update" or
                 command == "snapshot" or command == "rollback" or command == "history") {
            if (name.empty()) {
                cout << "Invalid Input Format" << endl;
                continue;
            }
            if (!files.contains(name)) {
                cout << "File named " << name << " not found" << endl;
                continue;
            }
            File &file = files[name];
            if (command == "insert" or command == "update") {
                if (command == "insert") file.insert(rest);
                else file.update(rest);
                recent.increase(name, ++edits);
                biggest.increase(name, file.no_of_vers());
                cout << "Content " << (command == "insert" ? "inserted" : "updated") << " successfully" << endl;
            }
            else if (command == "snapshot") file.snapshot(rest);
            else if (command == "rollback") {
                if (rest.empty()) file.rollback_to_parent();
                else if (to_number(rest, num)) file.rollback(num);
                else cout << "Invalid Input Format" << endl;
            }
            else if (!rest.empty()) cout << "Invalid Input Format" << endl;
            else if (command == "read") cout << file.read() << endl;
            else file.history();
        }
        else cout << "Invalid Input Format" << endl;
    }
    return 0;
}
