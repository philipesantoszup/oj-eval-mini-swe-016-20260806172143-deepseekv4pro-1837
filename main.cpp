#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <sstream>
#include <cstdint>
#include <cstring>

using namespace std;

const string DB_FILENAME = "database.data";

void saveDatabase(const map<string, set<int>>& db) {
    ofstream ofs(DB_FILENAME, ios::binary | ios::trunc);
    if (!ofs) {
        cerr << "Error opening file for writing" << endl;
        exit(1);
    }
    int32_t numIndices = db.size();
    ofs.write(reinterpret_cast<const char*>(&numIndices), sizeof(numIndices));
    for (const auto& [index, values] : db) {
        uint8_t len = index.size();
        ofs.write(reinterpret_cast<const char*>(&len), sizeof(len));
        ofs.write(index.data(), len);
        int32_t numValues = values.size();
        ofs.write(reinterpret_cast<const char*>(&numValues), sizeof(numValues));
        for (int v : values) {
            ofs.write(reinterpret_cast<const char*>(&v), sizeof(v));
        }
    }
}

void loadDatabase(map<string, set<int>>& db) {
    ifstream ifs(DB_FILENAME, ios::binary);
    if (!ifs) {
        // File doesn't exist, start with empty database
        return;
    }
    int32_t numIndices;
    ifs.read(reinterpret_cast<char*>(&numIndices), sizeof(numIndices));
    for (int32_t i = 0; i < numIndices; ++i) {
        uint8_t len;
        ifs.read(reinterpret_cast<char*>(&len), sizeof(len));
        string index(len, '\0');
        ifs.read(&index[0], len);
        int32_t numValues;
        ifs.read(reinterpret_cast<char*>(&numValues), sizeof(numValues));
        set<int> values;
        for (int32_t j = 0; j < numValues; ++j) {
            int v;
            ifs.read(reinterpret_cast<char*>(&v), sizeof(v));
            values.insert(v);
        }
        db[index] = values;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<string, set<int>> db;
    loadDatabase(db);

    int n;
    cin >> n;
    cin.ignore(); // ignore newline after n

    string line;
    for (int i = 0; i < n; ++i) {
        getline(cin, line);
        if (line.empty()) continue;
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "insert") {
            string index;
            int value;
            iss >> index >> value;
            db[index].insert(value);
        } else if (cmd == "delete") {
            string index;
            int value;
            iss >> index >> value;
            auto it = db.find(index);
            if (it != db.end()) {
                it->second.erase(value);
                if (it->second.empty()) {
                    db.erase(it);
                }
            }
        } else if (cmd == "find") {
            string index;
            iss >> index;
            auto it = db.find(index);
            if (it == db.end() || it->second.empty()) {
                cout << "null\n";
            } else {
                bool first = true;
                for (int v : it->second) {
                    if (!first) cout << ' ';
                    cout << v;
                    first = false;
                }
                cout << '\n';
            }
        }
    }

    saveDatabase(db);
    return 0;
}
