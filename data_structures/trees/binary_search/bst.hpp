#pragma once

#include <cstddef>
#include <iostream>
#include <queue>
#include <stack>

class BinarySearchTree {
private:
    struct Node {
        int value;
        Node* left;
        Node* right;

        Node(int value);
    };

    Node* root;
    size_t size;

    // Recursive helpers
    Node* insert(Node* node, int value);
    Node* remove(Node* node, int value);
    Node* search(Node* node, int value) const;

    Node* find_min(Node* node) const;
    Node* find_max(Node* node) const;

    int height(Node* node) const;
    void clear(Node* node);

    // Recursive traversals
    void inorder(Node* node) const;
    void preorder(Node* node) const;
    void postorder(Node* node) const;

public:
    // Constructor and destructor
    BinarySearchTree();
    ~BinarySearchTree();

    // Basic operations
    void insert(int value);
    bool remove(int value);
    bool contains(int value) const;

    int find_min() const;
    int find_max() const;

    size_t get_size() const;
    bool empty() const;
    void clear();

    // Recursive traversals (DFS)
    void inorder_recursive() const;
    void preorder_recursive() const;
    void postorder_recursive() const;

    // Iterative traversals (DFS)
    void inorder_iterative() const;
    void preorder_iterative() const;
    void postorder_iterative() const;

    // Breadth-First Search (BFS)
    void level_order() const;

    // Height
    int height() const;

    friend std::ostream& operator<<(
        std::ostream& os,
        const BinarySearchTree& tree
    );
};
