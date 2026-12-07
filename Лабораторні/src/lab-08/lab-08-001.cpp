#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <new>
#include <random>
#include <sstream>
#include <string>

void bubbleSort(int* array, int size) {
    if (array == nullptr || size < 2) return;
    for (int end = size - 1; end > 0; --end) {
        bool swapped = false;
        for (int i = 0; i < end; ++i) {
            if (array[i] > array[i + 1]) {
                std::swap(array[i], array[i + 1]);
                swapped = true;
            }
        }
        // Найбільше значення поточного префікса вже стоїть на позиції end.
        if (!swapped) break;
    }
}

void printPreview(const int* array, int size) {
    if (size == 0) {
        std::cout << "(empty)";
    }
    const int shown = (size < 20) ? size : 20;
    for (int i = 0; i < shown; ++i) std::cout << array[i] << ' ';
    if (size > shown) std::cout << "...";
    std::cout << '\n';
}

int main() {
    const int maximumSize = 200000; // Навчальна межа, охоплює всі задані розміри.
    const int repeats = 5;
    std::cout << "Bubble sort\nArray size (0.." << maximumSize << "): ";
    std::string line;
    long long enteredSize = 0;
    if (!std::getline(std::cin, line)) {
        std::cerr << "Input error\n";
        return 1;
    }
    std::istringstream input(line);
    std::string extra;
    if (!(input >> enteredSize) || (input >> extra) ||
        enteredSize < 0 || enteredSize > maximumSize) {
        std::cerr << "Expected one integer from 0 to " << maximumSize << "\n";
        return 1;
    }
    const int size = static_cast<int>(enteredSize);
    // Для порожнього масиву лишаємо одну невикористану комірку.
    const int capacity = (size == 0) ? 1 : size;
    int* original = new (std::nothrow) int[capacity];
    int* working = new (std::nothrow) int[capacity];
    if (original == nullptr || working == nullptr) {
        delete[] original;
        delete[] working;
        std::cerr << "Allocation failed\n";
        return 1;
    }

    // Ті самі параметри генератора в усіх трьох прикладах.
    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> distribution(-100000, 100000);
    for (int i = 0; i < size; ++i) original[i] = distribution(generator);
    std::cout << "Input (first 20): ";
    printPreview(original, size);

    double measurements[repeats] = {};
    for (int run = 0; run < repeats; ++run) {
        // Відновлення даних не належить до вимірюваного інтервалу.
        std::copy(original, original + size, working);
        const auto start = std::chrono::steady_clock::now();
        bubbleSort(working, size);
        const auto finish = std::chrono::steady_clock::now();
        measurements[run] =
            std::chrono::duration<double, std::micro>(finish - start).count();

        // Перевірка поза вимірюванням також робить результат обчислення спостережуваним.
        if (!std::is_sorted(working, working + size)) {
            delete[] original;
            delete[] working;
            std::cerr << "Sorting failed\n";
            return 1;
        }
    }

    std::cout << "Output (first 20): ";
    printPreview(working, size);
    // std::sort сортує лише п'ять вимірів, а не навчальний масив.
    std::sort(measurements, measurements + repeats);
    std::cout << std::fixed << std::setprecision(3)
              << "n=" << size << ", repeats=" << repeats
              << ", median_us=" << measurements[repeats / 2]
              << ", min_us=" << measurements[0]
              << ", max_us=" << measurements[repeats - 1] << '\n';
    delete[] original;
    delete[] working;
    return 0;
}
