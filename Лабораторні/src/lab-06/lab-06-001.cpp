#include "search-demo.h"

int main() {
    const SearchMethod method = {"Naive", naiveSearch};
    return runExamples(&method, 1, false);
}
