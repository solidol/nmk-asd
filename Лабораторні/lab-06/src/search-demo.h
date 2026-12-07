#ifndef LAB06_SEARCH_DEMO_H
#define LAB06_SEARCH_DEMO_H

#include "text-search.h"
#include <algorithm>
#include <chrono>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <stdexcept>

struct SearchMethod {
    const char* name;
    SearchFunction search;
};

struct Measurement {
    Positions positions;
    double median;
    double minimum;
    double maximum;
};

inline Measurement measure(SearchFunction search, const std::string& text,
                           const std::string& pattern, bool firstOnly) {
    const int repeats = 5;
    double times[repeats] = {};
    Positions expected;
    for (int run = 0; run < repeats; ++run) {
        const auto start = std::chrono::steady_clock::now();
        Positions result = search(text, pattern, firstOnly);
        const auto finish = std::chrono::steady_clock::now();
        times[run] = std::chrono::duration<double, std::micro>(finish - start).count();
        if (run == 0) expected = result;
        else if (result != expected) throw std::runtime_error("Inconsistent results");
    }
    std::sort(times, times + repeats); // Лише п'ять тривалостей.
    return Measurement{expected, times[repeats / 2], times[0], times[repeats - 1]};
}

inline void writeMeasurement(std::ostream& out, const char* mode, const Measurement& value) {
    out << mode << " positions:";
    if (value.positions.empty()) out << " not found";
    else for (std::size_t position : value.positions) out << ' ' << position;
    out << std::fixed << std::setprecision(3)
        << "\nmedian_us: " << value.median
        << "\nmin_us: " << value.minimum << "\nmax_us: " << value.maximum << '\n';
}

inline int runExamples(const SearchMethod* methods, int count, bool saveFiles) {
    try {
        std::cout << "Input file path: ";
        std::string path;
        if (!std::getline(std::cin, path) || path.empty()) throw std::runtime_error("Expected file path");
        std::cout << "Search pattern (case-sensitive): ";
        std::string pattern;
        if (!std::getline(std::cin, pattern) || pattern.empty()) throw std::runtime_error("Expected nonempty pattern");

        std::ifstream input(path.c_str(), std::ios::binary);
        if (!input) throw std::runtime_error("Cannot open input file");
        // Бінарний режим зберігає реальні байтові позиції, зокрема CRLF.
        const std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
        if (input.bad()) throw std::runtime_error("Cannot read input file");
        input.close();

        std::ofstream report;
        std::ofstream positionFile;
        if (saveFiles) {
            report.open((path + ".search-report.txt").c_str(), std::ios::binary);
            positionFile.open((path + ".search-positions.txt").c_str(), std::ios::binary);
            if (!report || !positionFile) throw std::runtime_error("Cannot open output files");
            report << "input file: " << path << "\nsearch pattern: " << pattern
                   << "\ntext_bytes: " << text.size() << "\nrepeats: 5\n";
        }
        std::cout << "input file: " << path << "\nsearch pattern: " << pattern
                  << "\ntext_bytes: " << text.size() << "\nrepeats: 5\n";

        Positions reference;
        for (int i = 0; i < count; ++i) {
            const Measurement first = measure(methods[i].search, text, pattern, true);
            const Measurement all = measure(methods[i].search, text, pattern, false);
            if (i == 0) reference = all.positions;
            else if (all.positions != reference) throw std::runtime_error("Algorithms disagree");
            Positions expectedFirst;
            if (!all.positions.empty()) expectedFirst.push_back(all.positions.front());
            if (first.positions != expectedFirst) throw std::runtime_error("First/all mismatch");
            std::cout << "\nalgorithm: " << methods[i].name << '\n';
            writeMeasurement(std::cout, "first", first);
            writeMeasurement(std::cout, "all", all);
            if (saveFiles) {
                report << "\nalgorithm: " << methods[i].name << '\n';
                writeMeasurement(report, "first", first);
                writeMeasurement(report, "all", all);
                positionFile << methods[i].name << ':';
                for (std::size_t position : all.positions) positionFile << ' ' << position;
                positionFile << '\n';
            }
        }
        if (saveFiles) {
            report.close();
            positionFile.close();
            if (!report || !positionFile) throw std::runtime_error("Cannot write output files");
            std::cout << "Saved: " << path << ".search-report.txt and "
                      << path << ".search-positions.txt\n";
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

#endif
