#include "search-demo.h"

int main() {
    const SearchMethod methods[] = {
        {"Naive", naiveSearch},
        {"KMP", kmpSearch},
        {"BM bad-character", boyerMooreSearch}
    };
    return runExamples(methods, 3, true);
}
