#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include "object.h"
using namespace std;

// CSV ADAPTER
class CSVAdapter {
public:
    static vector<Person> load(const string& path) {
        vector<Person> records;
        ifstream file(path);

        if (!file.is_open()) {
            cerr << "[CSVAdapter] Error: no se pudo abrir \"" << path << "\"\n";
            return records;
        }

        string line;
        getline(file, line);
        if (!isHeader(line)) {
            parseLine(line, records);
        }

        while (getline(file, line)) {
            if (!line.empty()) {
                parseLine(line, records);
            }
        }

        return records;
    }

private:
    static bool isHeader(const string& line) {
        string first;
        istringstream ss(line);
        getline(ss, first, ',');
        for (char c : first) {
            if (!isdigit(static_cast<unsigned char>(c))) return true;
        }
        return false;
    }

    static void parseLine(const string& line, vector<Person>& records) {
        istringstream ss(line);
        vector<string> fields;
        string field;

        while (getline(ss, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() < 3) return;

        Person p;
        p.dni     = fields[0];
        p.name    = fields[1];
        p.surname = fields[2];
        records.push_back(p);
    }
};
