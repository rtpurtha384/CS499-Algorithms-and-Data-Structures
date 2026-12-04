// Import the needed libraries and header files
#include "../../AVLTree.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Helper function to create test courses
static Course makeCourse(const std::string& id) {
    return Course{ id, "Course " + id, {} };
}

// Test all four AVL rotation cases
static void checkRotation(const std::vector<std::string>& ids) {
    AVLTree tree;

    for (const auto& id : ids) {
        bool inserted = tree.insert(makeCourse(id));
        assert(inserted);
        assert(tree.isBalanced());
    }

    assert(tree.height() == 2);
    assert(tree.size() == 3);

    std::vector<std::string> ordered;

    tree.inOrder([&](const Course& c) {
        ordered.push_back(c.courseNumber);
        });

    assert((ordered == std::vector<std::string>{"10", "20", "30"}));

    for (const auto& id : ids) {
        assert(tree.search(id) != nullptr);
    }
}

// Test deletion of a leaf node
static void testDeleteLeaf() {
    AVLTree tree;

    tree.insert(makeCourse("CSCI200"));
    tree.insert(makeCourse("CSCI100"));
    tree.insert(makeCourse("CSCI300"));

    bool removed = tree.remove("CSCI100");
    assert(removed);

    assert(tree.search("CSCI100") == nullptr);
    assert(tree.search("CSCI200") != nullptr);
    assert(tree.search("CSCI300") != nullptr);

    assert(tree.size() == 2);
    assert(tree.isBalanced());

    std::cout << "PASS: Leaf deletion\n";
}

// Test deletion of a node with one child
static void testDeleteOneChild() {
    AVLTree tree;

    tree.insert(makeCourse("CSCI200"));
    tree.insert(makeCourse("CSCI100"));
    tree.insert(makeCourse("CSCI300"));
    tree.insert(makeCourse("CSCI250"));

    // CSCI300 has one child: CSCI250
    bool removed = tree.remove("CSCI300");
    assert(removed);

    assert(tree.search("CSCI300") == nullptr);
    assert(tree.search("CSCI250") != nullptr);

    assert(tree.size() == 3);
    assert(tree.isBalanced());

    std::cout << "PASS: One-child deletion\n";
}

// Test deletion of a node with two children
static void testDeleteTwoChildren() {
    AVLTree tree;

    tree.insert(makeCourse("CSCI200"));
    tree.insert(makeCourse("CSCI100"));
    tree.insert(makeCourse("CSCI300"));
    tree.insert(makeCourse("CSCI250"));
    tree.insert(makeCourse("CSCI350"));

    // CSCI300 has two children
    bool removed = tree.remove("CSCI300");
    assert(removed);

    assert(tree.search("CSCI300") == nullptr);
    assert(tree.search("CSCI250") != nullptr);
    assert(tree.search("CSCI350") != nullptr);

    assert(tree.size() == 4);
    assert(tree.isBalanced());

    std::cout << "PASS: Two-child deletion\n";
}

// Test removal of a nonexistent course
static void testDeleteNonexistent() {
    AVLTree tree;

    tree.insert(makeCourse("CSCI100"));
    tree.insert(makeCourse("CSCI200"));

    bool removed = tree.remove("CSCI999");
    assert(!removed);

    assert(tree.size() == 2);
    assert(tree.search("CSCI100") != nullptr);
    assert(tree.search("CSCI200") != nullptr);
    assert(tree.isBalanced());

    std::cout << "PASS: Nonexistent course deletion\n";
}

// Test AVL rebalancing after deletion
static void testDeleteRebalancing() {
    AVLTree tree;

    tree.insert(makeCourse("CSCI300"));
    tree.insert(makeCourse("CSCI200"));
    tree.insert(makeCourse("CSCI400"));
    tree.insert(makeCourse("CSCI100"));

    // Removing CSCI400 creates a left-heavy imbalance
    bool removed = tree.remove("CSCI400");
    assert(removed);

    assert(tree.search("CSCI400") == nullptr);
    assert(tree.search("CSCI100") != nullptr);
    assert(tree.search("CSCI200") != nullptr);
    assert(tree.search("CSCI300") != nullptr);

    assert(tree.size() == 3);
    assert(tree.height() == 2);
    assert(tree.isBalanced());

    std::cout << "PASS: Deletion rebalancing\n";
}

// Stress test repeated AVL deletion
static void testRepeatedDeletion() {
    AVLTree tree;

    // Insert 1,000 courses
    for (int i = 0; i < 1000; ++i) {
        std::string key = "CSCI" + std::to_string(1000 + i);

        bool inserted = tree.insert(makeCourse(key));
        assert(inserted);
        assert(tree.isBalanced());
    }

    assert(tree.size() == 1000);

    // Remove the first 999 courses
    for (int i = 0; i < 999; ++i) {
        std::string key = "CSCI" + std::to_string(1000 + i);

        bool removed = tree.remove(key);
        assert(removed);

        assert(tree.search(key) == nullptr);
        assert(tree.isBalanced());
    }

    assert(tree.size() == 1);
    assert(tree.search("CSCI1999") != nullptr);

    // Remove the final course
    bool removed = tree.remove("CSCI1999");
    assert(removed);

    assert(tree.size() == 0);
    assert(tree.height() == 0);
    assert(tree.isBalanced());

    std::cout << "PASS: Repeated deletion stress test\n";
}

int main() {
    // Test all four AVL rotations
    checkRotation({ "30", "20", "10" }); // LL
    checkRotation({ "10", "20", "30" }); // RR
    checkRotation({ "30", "10", "20" }); // LR
    checkRotation({ "10", "30", "20" }); // RL

    AVLTree tree;

    // Test searching an empty tree
    assert(tree.search("CS101") == nullptr);
    assert(tree.height() == 0);

    // Test rejecting an empty course number
    bool emptyInserted = tree.insert(makeCourse(""));
    assert(!emptyInserted);

    // Insert 1,000 courses in sorted order
    for (int i = 0; i < 1000; ++i) {
        std::string id = "CS" + std::to_string(10000 + i);

        bool inserted = tree.insert(makeCourse(id));
        assert(inserted);
        assert(tree.isBalanced());
    }

    assert(tree.size() == 1000);
    assert(tree.height() <= 11);

    // Test duplicate course rejection
    bool duplicateInserted = tree.insert(makeCourse("CS10000"));
    assert(!duplicateInserted);

    assert(tree.size() == 1000);
    assert(tree.search("CS10000") != nullptr);
    assert(tree.search("CS99999") == nullptr);

    // Verify ascending course-number order
    std::string previous;

    tree.inOrder([&](const Course& c) {
        assert(previous.empty() || previous < c.courseNumber);
        previous = c.courseNumber;
        });

    std::cout
        << "PASS: Four rotations, sorted traversal, search, duplicates, "
        << "height and 1000 sorted inserts.\n";

	// Avl deletion tests
    testDeleteLeaf();
    testDeleteOneChild();
    testDeleteTwoChildren();
    testDeleteNonexistent();
    testDeleteRebalancing();
    testRepeatedDeletion();

    std::cout
        << "\nPASS: All AVL deletion tests completed.\n";

    return 0;
}

