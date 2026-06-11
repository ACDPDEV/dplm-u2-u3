#include <regex>
#include <chrono>
#include <numeric>
#include <vector>
#include "object.h"
using namespace std;

struct FilterResult {
    vector<Person> matches;
    long long elapsedUs;
};

class FilterAlgorithm {
public:
    static FilterResult run(
        const vector<Person>& data,
        const regex&pattern)
    {
        FilterResult result;

        auto start = chrono::high_resolution_clock::now();

        for (const auto& person : data) {
            if (regex_search(person.asString(), pattern)) {
                result.matches.push_back(person);
            }
        }

        auto end = chrono::high_resolution_clock::now();
        result.elapsedUs = chrono::duration_cast<chrono::microseconds>(end - start).count();

        return result;
    }

    static double runAverage(
        const vector<Person>& data,
        const regex& pattern,
        int repetitions = 5) {
            vector<long long> times;
            times.reserve(repetitions);

            for (int i = 0; i < repetitions; ++i) {
                times.push_back(run(data, pattern).elapsedUs);
        }

        double sum = accumulate(times.begin(), times.end(), 0LL);
        return sum / repetitions;
    }
};
