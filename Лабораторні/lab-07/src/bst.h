#ifndef LAB07_BST_H
#define LAB07_BST_H

#include <iostream>
#include <sstream>
#include <string>

struct Node {
    int key;
    Node* left;
    Node* right;
};

inline bool insert(Node*& root, int key) {
    Node** link = &root;
    while (*link != nullptr) {
        if (key == (*link)->key) return false;
        link = (key < (*link)->key) ? &(*link)->left : &(*link)->right;
    }
    // При відмові new наявне дерево не змінюється.
    *link = new Node{key, nullptr, nullptr};
    return true;
}

inline const Node* search(const Node* root, int key, int& comparisons) {
    comparisons = 0;
    while (root != nullptr) {
        ++comparisons; // Порівняння ключів ==.
        if (key == root->key) return root;
        ++comparisons; // Порівняння ключів <.
        root = (key < root->key) ? root->left : root->right;
    }
    return nullptr;
}

inline bool erase(Node*& root, int key) {
    Node** link = &root;
    while (*link != nullptr && (*link)->key != key) {
        link = (key < (*link)->key) ? &(*link)->left : &(*link)->right;
    }
    if (*link == nullptr) return false;
    Node* removed = *link;
    if (removed->left != nullptr && removed->right != nullptr) {
        // Знаходимо наступника та змінюємо саме зв'язок, який вів до нього.
        Node** successor = &removed->right;
        while ((*successor)->left != nullptr) successor = &(*successor)->left;
        removed->key = (*successor)->key;
        removed = *successor;
        *successor = removed->right;
    } else {
        *link = (removed->left != nullptr) ? removed->left : removed->right;
    }
    delete removed;
    return true;
}

inline void printInorder(const Node* root) {
    if (root == nullptr) return;
    printInorder(root->left);
    std::cout << root->key << ' ';
    printInorder(root->right);
}

inline void clear(Node*& root) {
    if (root == nullptr) return;
    clear(root->left);
    clear(root->right);
    delete root;
    root = nullptr;
}

inline bool readInteger(const char* prompt, int& value) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream input(line);
    std::string extra;
    return static_cast<bool>(input >> value) && !(input >> extra);
}

#endif
