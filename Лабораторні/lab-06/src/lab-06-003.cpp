#include "search-demo.h"

int main() {
    const SearchMethod method = {"BM bad-character", boyerMooreSearch};
    return runExamples(&method, 1, false);
}
