// Import the necessary libraries for input/output, string manipulation, file handling, and data structures
#include "AVLTree.h"
#include <algorithm>
#include <cmath>

// Constructor and destructor
AVLTree::~AVLTree() { destroy(root_); }

// Helper functions for AVL tree operations
int AVLTree::nodeHeight(const Node* node) { return node ? node->height : 0; }

// Calculate the balance factor of a node
int AVLTree::balanceFactor(const Node* node) {
    return node ? nodeHeight(node->left) - nodeHeight(node->right) : 0;
}

// Update the height of a node based on its children's heights
void AVLTree::updateHeight(Node* node) {
    node->height = 1 + std::max(nodeHeight(node->left), nodeHeight(node->right));
}

// Perform a right rotation on a node by making its left child the new root of the subtree
AVLTree::Node* AVLTree::rotateRight(Node* node) {
    Node* newRoot = node->left;
    Node* middle = newRoot->right;
    newRoot->right = node;
    node->left = middle;
    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

// Perform a left rotation on a node by making its right child the new root of the subtree
AVLTree::Node* AVLTree::rotateLeft(Node* node) {
    Node* newRoot = node->right;
    Node* middle = newRoot->left;
    newRoot->left = node;
    node->right = middle;
    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

// Rebalance the AVL tree starting from a given node by checking its balance factor and performing rotations if necessary
AVLTree::Node* AVLTree::rebalance(Node* node) {
    if (node == nullptr) {
        return nullptr;
    }

    updateHeight(node);

    int balance = balanceFactor(node);

    // Left-heavy subtree
    if (balance > 1) {

        // Left-right imbalance
        if (balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }

        // Left-left imbalance
        return rotateRight(node);
    }

    // Right-heavy subtree
    if (balance < -1) {

        // Right-left imbalance
        if (balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
        }

        // Right-right imbalance
        return rotateLeft(node);
    }

    return node;
}

// Remove a node with the specified key from the AVL tree, maintaining balance and returning the new root of the subtree
AVLTree::Node* AVLTree::removeNode(
    Node* node,
    const std::string& key,
    bool& removed
) {
    if (node == nullptr) {
        return nullptr;
    }

    if (key < node->course.courseNumber) {
        node->left = removeNode(node->left, key, removed);
    }
    else if (key > node->course.courseNumber) {
        node->right = removeNode(node->right, key, removed);
    }
    else {
        // Found the course to remove
        removed = true;

        // Case 1: Leaf node
        // Case 2: Node with only one child
        if (node->left == nullptr || node->right == nullptr) {
            Node* child = node->left != nullptr
                ? node->left
                : node->right;

            delete node;
            return child;
        }

        // Case 3: Node with two children
        // Find the smallest course in the right subtree
        Node* successor = node->right;

        while (successor->left != nullptr) {
            successor = successor->left;
        }

        // Replace this node's course with its successor
        node->course = successor->course;

        // Remove the original successor node
        bool successorRemoved = false;

        node->right = removeNode(
            node->right,
            successor->course.courseNumber,
            successorRemoved
        );
    }

    // Restore AVL balance on the way back up
    return rebalance(node);
}

// Insert a new course into the AVL tree, maintaining balance and returning the new root of the subtree
AVLTree::Node* AVLTree::insertNode(Node* node, const Course& course, bool& inserted) {
	// Base case: If the current node is null, create a new node with the course and mark it as inserted
    if (!node) {
        inserted = true;
        return new Node(course);
    }

	// Compare the course number of the new course with the current node's course number to determine where to insert it
    if (course.courseNumber < node->course.courseNumber) {
        node->left = insertNode(node->left, course, inserted);
    } 
	// If the new course number is greater, insert it into the right subtree
    else if (course.courseNumber > node->course.courseNumber) {
        node->right = insertNode(node->right, course, inserted);
    } 
    else {
        return node; // Do not create duplicate course IDs.
    }

	// After insertion, update the height of the current node and check for balance
    updateHeight(node);
    const int balance = balanceFactor(node);

	// If the balance factor indicates that the tree is unbalanced, perform the appropriate rotations to restore balance
    if (balance > 1) {
        if (balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left); // Left-right case.
        }
        return rotateRight(node); // Left-left case (or final LR step).
    }

	// If the balance factor indicates that the tree is unbalanced, perform the appropriate rotations to restore balance
    if (balance < -1) {
        if (balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right); // Right-left case.
        }
        return rotateLeft(node); // Right-right case (or final RL step).
    }

    return node;
}

// Public interface methods for AVL tree operations
// Insert a course into the AVL tree, returning true if successful and false if the course number is empty or already exists
bool AVLTree::insert(const Course& course) {
    if (course.courseNumber.empty()) return false;
    bool inserted = false;
    root_ = insertNode(root_, course, inserted);
    if (inserted) ++count_;
    return inserted;
}

// Remove a course from the AVL tree by its course number, returning true if successful and false if the course number does not exist
bool AVLTree::remove(const std::string& courseNumber) {
    bool removed = false;

    root_ = removeNode(root_, courseNumber, removed);

    if (removed) {
        --count_;
    }

    return removed;
}

// Search for a course in the AVL tree by its course number, returning a pointer to the course if found or nullptr if not found
const Course* AVLTree::search(const std::string& courseNumber) const {
    const Node* current = root_;
    while (current) {
        if (courseNumber == current->course.courseNumber) return &current->course;
        current = courseNumber < current->course.courseNumber
            ? current->left : current->right;
    }
    return nullptr;
}

// Traverse the AVL tree in-order and apply the visitor function to each course
void AVLTree::traverse(const Node* node, const std::function<void(const Course&)>& visitor) {
    if (!node) return;
    traverse(node->left, visitor);
    visitor(node->course);
    traverse(node->right, visitor);
}

// Perform an in-order traversal of the AVL tree and apply the visitor function to each course
void AVLTree::inOrder(const std::function<void(const Course&)>& visitor) const {
    traverse(root_, visitor);
}

// Return the height of the AVL tree, which is the height of the root node
int AVLTree::height() const { return nodeHeight(root_); }
std::size_t AVLTree::size() const { return count_; }

// Validate the AVL tree structure by checking the binary search tree property and balance factor for each node
bool AVLTree::validate(const Node* node, const std::string* lower, const std::string* upper, int& actualHeight) {
	// Base case: If the current node is null, set the actual height to 0 and return true
    if (!node) { actualHeight = 0; return true; }

	// Check if the current node's course number is within the specified bounds (lower and upper)
    const std::string& key = node->course.courseNumber;

	// If the current node's course number is less than or equal to the lower bound or greater than or equal to the upper bound, return false
    if ((lower && key <= *lower) || (upper && key >= *upper)) return false;

    int leftHeight = 0, rightHeight = 0;

	// Recursively validate the left and right subtrees, updating the actual height of the current node
    if (!validate(node->left, lower, &key, leftHeight) || !validate(node->right, &key, upper, rightHeight)) return false;

	// Calculate the actual height of the current node based on the heights of its left and right subtrees
    actualHeight = 1 + std::max(leftHeight, rightHeight);
    return std::abs(leftHeight - rightHeight) <= 1 && node->height == actualHeight;
}

// Check if the AVL tree is balanced by validating the entire tree structure
bool AVLTree::isBalanced() const {
    int actualHeight = 0;
    return validate(root_, nullptr, nullptr, actualHeight);
}

// Recursively destroy the AVL tree by deleting all nodes in post-order traversal
void AVLTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}
