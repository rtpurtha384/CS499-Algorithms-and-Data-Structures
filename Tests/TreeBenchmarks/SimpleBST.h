#pragma once

#include "../../Course.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

// A simple binary search tree (BST) implementation for storing Course objects.
class SimpleBST {
private:
    struct Node {
        Course course;
        Node* left = nullptr;
        Node* right = nullptr;

        explicit Node(const Course& value) : course(value) {}
    };

    Node* root_ = nullptr;
    std::size_t count_ = 0;

public:
    SimpleBST() = default;

    SimpleBST(const SimpleBST&) = delete;
    SimpleBST& operator=(const SimpleBST&) = delete;

	// Destructor to clean up the tree nodes iteratively to avoid stack overflow on deep trees.
    ~SimpleBST() {
        // Iterative cleanup avoids deep recursive destruction
        // when sorted input produces a skewed tree.
        std::vector<Node*> pending;

        if (root_ != nullptr) {
            pending.push_back(root_);
        }

        while (!pending.empty()) {
            Node* node = pending.back();
            pending.pop_back();

            if (node->left != nullptr) {
                pending.push_back(node->left);
            }

            if (node->right != nullptr) {
                pending.push_back(node->right);
            }

            delete node;
        }
    }

	// Inserts a course into the BST. Returns false if the course number is empty or already exists in the tree.
    bool insert(const Course& course) {
        if (course.courseNumber.empty()) {
            return false;
        }

        Node** current = &root_;

        while (*current != nullptr) {
            if (course.courseNumber < (*current)->course.courseNumber) {
                current = &((*current)->left);
            }
            else if (course.courseNumber > (*current)->course.courseNumber) {
                current = &((*current)->right);
            }
            else {
                return false;
            }
        }

        *current = new Node(course);
        ++count_;
        return true;
    }

	// Searches for a course by its course number and returns a pointer to the Course object if found, or nullptr if not found.
    const Course* search(const std::string& key) const {
        Node* current = root_;

        while (current != nullptr) {
            if (key == current->course.courseNumber) {
                return &(current->course);
            }

            current = key < current->course.courseNumber
                ? current->left
                : current->right;
        }

        return nullptr;
    }

	// Returns the number of courses currently stored in the BST.
    std::size_t size() const {
        return count_;
    }

	// Calculates the height of the BST iteratively to avoid stack overflow on deep trees.
    int height() const {
        if (root_ == nullptr) {
            return 0;
        }

        int maximumHeight = 0;

		// Use a stack to perform an iterative depth-first traversal of the tree.
        std::vector<std::pair<Node*, int>> pending;
        pending.push_back({ root_, 1 });

		// Iterative height calculation avoids deep recursion for skewed trees.
        while (!pending.empty()) {
            auto entry = pending.back();
            pending.pop_back();

			// Extract the current node and its depth from the pending stack.
            Node* node = entry.first;
            int depth = entry.second;

			// Update the maximum height encountered so far.
            maximumHeight = std::max(maximumHeight, depth);

			// Add child nodes to the pending stack with incremented depth.
            if (node->left != nullptr) {
                pending.push_back({ node->left, depth + 1 });
            }

			// Add right child node to the pending stack with incremented depth.
            if (node->right != nullptr) {
                pending.push_back({ node->right, depth + 1 });
            }
        }

        return maximumHeight;
    }
};

