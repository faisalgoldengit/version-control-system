//
// Created by Sauvik on 06-09-2025.
//
#include "File.h"

bool isnumber(const string &s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!(c >= '0' && c <= '9')) return false;
    return true;
}
string get_lower(string in) {
    string out;
    for (auto &c : in) {
        if (c >= 'A' and c <= 'Z') c -= ('A' - 'a');
        out += c;
    }
    return out;
}
string split(string &filename, const string& inp) {
    string out;
    int j = 0;
    for (auto &c : inp) {
        if (c == ' ') break;
        filename += c;
        j++;
    }
    if (j == inp.size()) return "";
    return inp.substr(j+1);
}

void create_file(const string &fn, HashTable <File> &files) {
    File fl;
    fl.create(fn);
    files[fn] = fl;
}
void insert_ver(const string &fn, const string &c, HashTable <File> &files) {
    files[fn].insert_modify(c);
}
void update_ver(const string &fn, const string &c, HashTable <File> &files) {
    files[fn].update_modify(c);
}
void snapshot_ver(const string &fn, const string &m, HashTable <File> &files) {
    files[fn].snapshot_modify(m);
}
void rollback_ver(const string &fn, const int vi, HashTable <File> &files) {
    files[fn].rollback(vi);
}
void readfile(const string &fn, HashTable <File> &files) {
    cout << files[fn].read() << endl;
}
void history_ver(const string &fn, HashTable <File> &files) {
    files[fn].history_modify();
}

int main() {
    HashTable <File> files;
    recent_files rf;
    biggest_trees bg;
    while (true) {
        string input;
        getline(cin, input);
        if (get_lower(input.substr(0,6)) == "create" and input[6] == ' ') {
            string filename;
            string c = split(filename, input.substr(7));
            if (!c.empty()) cout << "Invalid Input Format" << endl;
            else if (files.contains(filename)) cout << "File Already Exists" << endl;
            else {
                create_file(filename, files);
                rf.push(filename,files[filename].lmt());
                bg.push(filename,files[filename].lmt());
                cout << "File created successfully" << endl;
            }
        }
        else if (get_lower(input.substr(0,4)) == "read" and input[4] == ' ') {
            string filename;
            string c = split(filename, input.substr(5));
            if (!c.empty()) cout << "Invalid Input Format" << endl;
            else if (!files.contains(filename)) cout << "Filed named " << filename << " not found" << endl;
            else readfile(filename, files);
        }
        else if (get_lower(input.substr(0,6)) == "insert" and input[6] == ' ') {
            string filename;
            string c = split(filename, input.substr(7));
            if (!files.contains(filename)) {
                cout << "Filed named " << filename << " not found" << endl;
                continue;
            }
            int v1 = files[filename].no_of_vers();
            insert_ver(filename, c, files);
            int v2 = files[filename].no_of_vers();
            rf.inc(filename,files[filename].lmt());
            if (v1 != v2) bg.inc(filename);
            cout << "Content inserted successfully" << endl;
        }
        else if (get_lower(input.substr(0,6)) == "update" and input[6] == ' ') {
            string filename;
            string c = split(filename, input.substr(7));
            if (!files.contains(filename)) {
                cout << "Filed named " << filename << " not found" << endl;
                continue;
            }
            int v1 = files[filename].no_of_vers();
            update_ver(filename, c, files);
            int v2 = files[filename].no_of_vers();
            rf.inc(filename,files[filename].lmt());
            if (v1 != v2) bg.inc(filename);
            cout << "Content updated successfully" << endl;
        }
        else if (get_lower(input.substr(0,8)) == "snapshot" and input[8] == ' ') {
            string filename;
            string m = split(filename, input.substr(9));
            if (!files.contains(filename)) {
                cout << "Filed named " << filename << " not found" << endl;
                continue;
            }
            snapshot_ver(filename, m, files);
        }
        else if (get_lower(input.substr(0,8)) == "rollback" and input[8] == ' ') {
            string filename;
            string vi = split(filename, input.substr(9));
            if (!files.contains(filename)) {
                cout << "Filed named " << filename << " not found" << endl;
                continue;
            }
            int v = -1;
            if (!vi.empty()) v = stoi(vi);
            rollback_ver(filename, v, files);

        }
        else if (get_lower(input.substr(0,7)) == "history" and input[7] == ' ') {
            string filename;
            string m = split(filename, input.substr(8));
            if (!m.empty()) cout << "Invalid Input Format" << endl;
            else if (!files.contains(filename)) {
                cout << "Filed named " << filename << " not found" << endl;
            }
            else history_ver(filename,files);
        }
        else if (get_lower(input.substr(0,12)) == "recent_files" and input[12] == ' ') {
            string num;
            string x = split(num, input.substr(13));
            if (!x.empty()) cout << "Invalid Input Format" << endl;
            else {
                if (!isnumber(num)) cout << "Invalid Input Format" << endl;
                else rf.display(stoi(num));
            }
        }
        else if (get_lower(input.substr(0,13)) == "biggest_trees" and input[13] == ' ') {
            string num;
            string x = split(num, input.substr(14));
            if (!x.empty()) cout << "Invalid Input Format" << endl;
            else {
                if (!isnumber(num)) cout << "Invalid Input Format" << endl;
                else bg.display(stoi(num));
            }
        }
        else if (get_lower(input) == "exit") break;
        else cout << "Invalid Input Format" << endl;
    }
    return 0;
}