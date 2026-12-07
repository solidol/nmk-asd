#include "search-demo.h"

int main() {
    const SearchMethod method = {"KMP", kmpSearch};
    return runExamples(&method, 1, false);
}
