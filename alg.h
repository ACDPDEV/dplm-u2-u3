#ifndef ALG_H
#define ALG_H

#include <regex>
#include <chrono>
#include <numeric>
#include <vector>
#include "object.h"

struct FilterResult {
    std::vector<Person> matches;
    long long elapsedUs;
};

class FilterAlgorithm {
public:
    static FilterResult run(
        const std::vector<Person>& data,
        const std::regex& pattern)
    {
        FilterResult result;

        auto start = std::chrono::high_resolution_clock::now();

        for (const auto& person : data) {
            if (std::regex_search(person.asString(), pattern)) {
                result.matches.push_back(person);
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        result.elapsedUs = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        return result;
    }

    static double runAverage(
        const std::vector<Person>& data,
        const std::regex& pattern,
        int repetitions = 5)
    {
        std::vector<long long> times;
        times.reserve(repetitions);

        for (int i = 0; i < repetitions; ++i) {
            times.push_back(run(data, pattern).elapsedUs);
        }

        double sum = std::accumulate(times.begin(), times.end(), 0LL);
        return sum / repetitions;
    }
};

#endif
