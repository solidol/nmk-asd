#ifndef LAB06_TEXT_SEARCH_H
#define LAB06_TEXT_SEARCH_H

#include <climits>
#include <cstddef>
#include <string>
#include <vector>

// Вектор зберігає лише результат; алгоритми пошуку реалізовані власноруч.
using Positions = std::vector<std::size_t>;
using SearchFunction = Positions (*)(const std::string&, const std::string&, bool);

inline Positions naiveSearch(const std::string& text, const std::string& pattern,
                             bool firstOnly) {
    Positions positions;
    const std::size_t n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return positions;
    for (std::size_t start = 0; start <= n - m; ++start) {
        std::size_t matched = 0;
        while (matched < m && text[start + matched] == pattern[matched]) ++matched;
        if (matched == m) {
            positions.push_back(start);
            if (firstOnly) break;
        }
    }
    return positions;
}

inline Positions kmpSearch(const std::string& text, const std::string& pattern,
                           bool firstOnly) {
    Positions positions;
    const std::size_t n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return positions;
    std::size_t* prefix = new std::size_t[m];
    prefix[0] = 0;
    for (std::size_t i = 1, matched = 0; i < m; ++i) {
        while (matched > 0 && pattern[i] != pattern[matched]) matched = prefix[matched - 1];
        if (pattern[i] == pattern[matched]) ++matched;
        prefix[i] = matched;
    }
    try {
        std::size_t matched = 0;
        for (std::size_t i = 0; i < n; ++i) {
            while (matched > 0 && text[i] != pattern[matched]) matched = prefix[matched - 1];
            if (text[i] == pattern[matched]) ++matched;
            if (matched == m) {
                positions.push_back(i + 1 - m);
                if (firstOnly) break;
                matched = prefix[matched - 1]; // Зберігаємо перекривні входження.
            }
        }
    } catch (...) {
        // push_back також може породити виняток: таблицю треба звільнити.
        delete[] prefix;
        throw;
    }
    delete[] prefix;
    return positions;
}

inline Positions boyerMooreSearch(const std::string& text, const std::string& pattern,
                                  bool firstOnly) {
    Positions positions;
    const std::size_t n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return positions;
    const std::size_t alphabetSize = static_cast<std::size_t>(UCHAR_MAX) + 1;
    // 0 означає відсутність байта; інакше зберігається остання позиція + 1.
    std::size_t last[alphabetSize] = {};
    for (std::size_t i = 0; i < m; ++i) {
        last[static_cast<unsigned char>(pattern[i])] = i + 1;
    }
    std::size_t start = 0;
    while (start <= n - m) {
        std::size_t remaining = m;
        while (remaining > 0 && pattern[remaining - 1] == text[start + remaining - 1]) {
            --remaining;
        }
        std::size_t shift = 1;
        if (remaining == 0) {
            positions.push_back(start);
            if (firstOnly) break;
            // Зсув на 1 після збігу не пропускає перекриття.
        } else {
            const unsigned char bad = static_cast<unsigned char>(text[start + remaining - 1]);
            if (remaining > last[bad]) shift = remaining - last[bad];
        }
        // Не допускаємо переповнення start та віднімання беззнакових індексів.
        if (shift > n - m - start) break;
        start += shift;
    }
    return positions;
}

#endif
