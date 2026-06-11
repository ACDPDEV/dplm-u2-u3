#include <iostream>
#include <vector>
#include <regex>
#include <chrono>
#include <iomanip>
#include "object.h"
#include "read_file.h"

std::string escapeRegex(const std::string& s) {
    std::string escaped;
    for (char c : s) {
        if (std::ispunct(static_cast<unsigned char>(c)) && c != ' ')
            escaped += '\\';
        escaped += c;
    }
    return escaped;
}

void runBenchmark(const std::string& label, const std::string& csvPath, int maxNames) {
    std::cout << "========================================\n";
    std::cout << "  " << label << "\n";
    std::cout << "========================================\n";

    std::vector<Person> data = CSVAdapter::load(csvPath);
    if (data.empty()) {
        std::cerr << "No se cargaron registros de " << csvPath << "\n\n";
        return;
    }
    std::cout << "Registros: " << data.size() << "\n\n";

    std::vector<std::string> targets;
    for (const auto& p : data) {
        if (p.name.size() >= 8 && (int)targets.size() < maxNames) {
            bool dup = false;
            for (const auto& t : targets) {
                if (t == p.name) { dup = true; break; }
            }
            if (!dup) targets.push_back(p.name);
        }
    }

    for (const auto& name : targets) {
        std::cout << "--- " << name << " ---\n";
        std::cout << std::left  << std::setw(6)  << "Chars"
                  << std::right << std::setw(20) << "Patron"
                  << std::right << std::setw(12) << "Coincid."
                  << std::right << std::setw(14) << "Tiempo (us)"
                  << "\n";
        std::cout << std::string(55, '-') << "\n";

        for (size_t len = 1; len <= name.size(); ++len) {
            std::string sub = name.substr(0, len);
            std::regex pat(escapeRegex(sub));

            int matches = 0;
            for (const auto& p : data) {
                if (std::regex_search(p.name, pat)) matches++;
            }

            auto s = std::chrono::high_resolution_clock::now();
            for (const auto& p : data) {
                std::regex_search(p.name, pat);
            }
            auto e = std::chrono::high_resolution_clock::now();
            double us = std::chrono::duration<double, std::micro>(e - s).count();

            std::cout << std::left  << std::setw(6)  << len
                      << std::right << std::setw(20) << sub
                      << std::right << std::setw(12) << matches
                      << std::right << std::setw(14) << std::fixed << std::setprecision(1) << us
                      << "\n";
        }
        std::cout << "\n";
    }
}

int main() {
    runBenchmark("100K registros",  "data/personas_100_000.csv", 2);
    runBenchmark("1M registros",    "data/personas_1_000_000.csv", 2);
    runBenchmark("10M registros",   "data/personas_10_000_000.csv", 1);
    return 0;
}
