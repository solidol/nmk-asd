#include "bst.h"
#include <chrono>
#include <iomanip>
#include <new>

int main() {
    Node* root = nullptr;
    try {
        const int keys[] = {50, 30, 20, 40, 70, 60, 80};
        for (int key : keys) insert(root, key);
        std::cout << "Inorder: ";
        printInorder(root);
        std::cout << '\n';
        int key = 0;
        if (!readInteger("Search key: ", key)) {
            clear(root);
            std::cerr << "Expected one integer\n";
            return 1;
        }
        int comparisons = 0;
        const auto start = std::chrono::steady_clock::now();
        const Node* found = search(root, key, comparisons);
        const auto finish = std::chrono::steady_clock::now();
        const double elapsed =
            std::chrono::duration<double, std::micro>(finish - start).count();
        std::cout << (found != nullptr ? "Found" : "Not found")
                  << ", comparisons=" << comparisons
                  << std::fixed << std::setprecision(3)
                  << ", search_us=" << elapsed << '\n';
        clear(root);
        clear(root); // Повторне очищення безпечне.
    } catch (const std::bad_alloc&) {
        clear(root);
        std::cerr << "Allocation failed\n";
        return 1;
    }
    return 0;
}
