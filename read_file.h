#ifndef READ_FILE_H
#define READ_FILE_H

#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include "object.h"

class CSVAdapter {
public:
    static std::vector<Person> load(const std::string& path) {
        std::vector<Person> records;
        std::ifstream file(path);

        if (!file.is_open()) {
            std::cerr << "[CSVAdapter] Error: no se pudo abrir \"" << path << "\"\n";
            return records;
        }

        std::string line;

        // Leer cabecera y descartarla
        if (std::getline(file, line)) {
            if (isHeader(line)) {
                // Es cabecera, la descartamos y continuamos
            } else {
                // No era cabecera, procesar la linea
                parseLine(line, records);
            }
        }

        while (std::getline(file, line)) {
            if (!line.empty()) {
                parseLine(line, records);
            }
        }

        return records;
    }

private:
    static bool isHeader(const std::string& line) {
        std::string first;
        std::istringstream ss(line);
        std::getline(ss, first, ',');
        for (char c : first) {
            if (!std::isdigit(static_cast<unsigned char>(c))) return true;
        }
        return false;
    }

    static void parseLine(const std::string& line, std::vector<Person>& records) {
        std::istringstream ss(line);
        std::vector<std::string> fields;
        std::string field;

        while (std::getline(ss, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() < 4) return;

        Person p;
        p.dni     = fields[0];
        p.name    = fields[1];
        p.surname = fields[2];
        p.gender  = fields[3][0];  // Primer caracter: 'M' o 'F'
        records.push_back(p);
    }
};

#endif
