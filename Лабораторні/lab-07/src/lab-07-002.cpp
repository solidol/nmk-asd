#include "bst.h"
#include <chrono>
#include <iomanip>
#include <new>
#include <random>

class Tree {
    Node* root = nullptr;
    int comparisons = 0;

public:
    Tree() = default;
    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;
    ~Tree() { clear(root); }

    bool add(int key) { return insert(root, key); }
    bool remove(int key) { return erase(root, key); }
    const Node* find(int key) { return search(root, key, comparisons); }
    int comparisonCount() const { return comparisons; }
    void print() const {
        if (root == nullptr) std::cout << "(empty)";
        printInorder(root);
        std::cout << '\n';
    }
};

int main() {
    try {
        Tree tree;
        int count = 0;
        if (!readInteger("Random insertion attempts (0..1000): ", count) ||
            count < 0 || count > 1000) {
            std::cerr << "Expected one integer from 0 to 1000\n";
            return 1;
        }
        std::mt19937 generator(2026);
        std::uniform_int_distribution<int> distribution(-1000, 1000);
        int inserted = 0;
        for (int i = 0; i < count; ++i) {
            if (tree.add(distribution(generator))) ++inserted;
        }
        std::cout << "Unique nodes: " << inserted << "\nInorder: ";
        tree.print();

        for (;;) {
            int action = 0;
            if (!readInteger("0 Exit, 1 Search, 2 Insert, 3 Delete, 4 Print: ", action)) {
                std::cerr << "Expected one integer\n";
                return 1;
            }
            if (action == 0) break;
            if (action == 4) { tree.print(); continue; }
            if (action < 1 || action > 3) {
                std::cout << "Unknown action\n";
                continue;
            }
            int key = 0;
            if (!readInteger("Key: ", key)) {
                std::cerr << "Expected one integer\n";
                return 1;
            }
            if (action == 1) {
                const auto start = std::chrono::steady_clock::now();
                const Node* found = tree.find(key);
                const auto finish = std::chrono::steady_clock::now();
                const double elapsed =
                    std::chrono::duration<double, std::micro>(finish - start).count();
                std::cout << (found != nullptr ? "Found" : "Not found")
                          << ", comparisons=" << tree.comparisonCount()
                          << std::fixed << std::setprecision(3)
                          << ", search_us=" << elapsed << '\n';
            } else if (action == 2) {
                if (inserted >= 1000) {
                    std::cout << "Node limit reached\n";
                } else if (tree.add(key)) {
                    ++inserted;
                    std::cout << "Inserted\n";
                } else std::cout << "Duplicate ignored\n";
            } else {
                if (tree.remove(key)) {
                    --inserted;
                    std::cout << "Deleted\n";
                } else std::cout << "Not found\n";
            }
        }
    } catch (const std::bad_alloc&) {
        // Деструктор Tree очищає всі успішно створені вузли.
        std::cerr << "Allocation failed\n";
        return 1;
    }
    return 0;
}
