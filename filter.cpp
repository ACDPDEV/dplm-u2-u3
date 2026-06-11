#include <iostream>
#include "alg.h"
#include "object.h"
#include "read_file.h"

int main() {
    const std::string CSV_PATH = "data/personas_100_000.csv";
    std::vector<Person> data = CSVAdapter::load(CSV_PATH);

    if (data.empty()) {
        std::cerr << "No se cargaron registros. Verifica el archivo CSV.\n";
        return 1;
    }
    std::cout << "Registros cargados: " << data.size() << "\n\n";

    struct Experiment {
        std::string level;
        std::string expression;
    };

    std::vector<Experiment> experiments = {
        { "Baja especificidad",  "\\d"        },
        { "Media especificidad", "^\\d{4}"    },
        { "Alta especificidad",  "^12345678$" },
    };

    const int REPETITIONS = 10;

    for (const auto& exp : experiments) {
        std::regex pattern(exp.expression);
        auto result = FilterAlgorithm::run(data, pattern);
        double avg = FilterAlgorithm::runAverage(data, pattern, REPETITIONS);

        std::cout << "=== " << exp.level << " ===\n";
        std::cout << "  Expresion regular : " << exp.expression << "\n";
        std::cout << "  Coincidencias     : " << result.matches.size() << "\n";
        std::cout << "  Tiempo (1 pasada) : " << result.elapsedUs << " us\n";
        std::cout << "  Promedio (" << REPETITIONS << " rep.) : " << avg << " us\n\n";
    }

    return 0;
}
