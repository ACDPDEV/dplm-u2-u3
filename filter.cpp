#include <iostream>
#include "alg.h"
#include "object.h"
#include "read_file.h"
using namespace std;

int main() {
    const string CSV_PATH = "/data/personas_10_000.csv";
    vector<Person> data = CSVAdapter::load(CSV_PATH);

    if (data.empty()) {
        cerr << "No se cargaron registros. Verifica el archivo CSV.\n";
        return 1;
    }
    cout << "Registros cargados: " << data.size() << "\n\n";



    struct Experiment {
        string level;
        string expression;
    };

    vector<Experiment> experiments = {
        { "Baja especificidad",  "\\d"        },
        { "Media especificidad", "^\\d{4}"    },
        { "Alta especificidad",  "^12345678$" },
    };

    const int REPETITIONS = 10;

    for (const auto& exp : experiments) {
        regex pattern(exp.expression);
        auto result = FilterAlgorithm::run(data, pattern);
        double avg = FilterAlgorithm::runAverage(data, pattern, REPETITIONS);

        cout << "=== " << exp.level << " ===\n";
        cout << "  Expresion regular : " << exp.expression << "\n";
        cout << "  Coincidencias     : " << result.matches.size() << "\n";
        cout << "  Tiempo (1 pasada) : " << result.elapsedUs << " µs\n";
        cout << "  Promedio (" << REPETITIONS << " rep.) : " << avg << " µs\n\n";
    }

    return 0;
}
