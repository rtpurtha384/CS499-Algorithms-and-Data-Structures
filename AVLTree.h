#pragma once
#include "Course.h"
#include <cstddef>
#include <functional>
#include <string>

class AVLTree {
public:
    AVLTree() = default;
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Returns false for an empty course number or an existing course number.
    bool insert(const Course& course);
    bool remove(const std::string& courseNumber);
    const Course* search(const std::string& courseNumber) const;
    void inOrder(const std::function<void(const Course&)>& visitor) const;
    int height() const;
    std::size_t size() const;
    bool isBalanced() const;

private:
    struct Node {
        Course course;
        Node* left = nullptr;
        Node* right = nullptr;
        int height = 1;
        explicit Node(const Course& value) : course(value) {}
    };
    Node* root_ = nullptr;
    std::size_t count_ = 0;

	// Helper functions for AVL tree operations
    static int nodeHeight(const Node* node);
    static int balanceFactor(const Node* node);
    static void updateHeight(Node* node);
    static Node* rotateLeft(Node* node);
    static Node* rotateRight(Node* node);
    static Node* insertNode(Node* node, const Course& course, bool& inserted);
    static void traverse(const Node* node, const std::function<void(const Course&)>& visitor);
    static void destroy(Node* node);
    static bool validate(const Node* node, const std::string* lower, const std::string* upper, int& actualHeight);
    static Node* removeNode(Node* node, const std::string& key, bool& removed);
    static Node* rebalance(Node* node);
};
