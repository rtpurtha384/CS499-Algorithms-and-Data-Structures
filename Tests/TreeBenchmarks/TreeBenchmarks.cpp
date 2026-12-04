/* Implement a benchmark program that measures the performance of two tree data structures : a simple binary search tree(BST) and an AVL tree.
* The program will generate a set of courses, insert them into both trees, and measure the time taken for insertion and search operations. 
* The results will be printed to the console and saved to a CSV file for further analysis.
*/
// Include project-specific headers
#include "SimpleBST.h"
#include "../../AVLTree.h"

// Import standard library headers
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

// Generate a benchmark course with a unique course number and title based on the provided number.
static Course makeCourse(int number) {
    std::string id = "CS" + std::to_string(100000 + number);
    return Course{ id, "Benchmark Course " + id, {} };
}

// Generate a vector of benchmark courses, optionally shuffled for random insertion order.
static std::vector<Course> makeCourses(int count, bool shuffled) {
    std::vector<Course> courses;
    courses.reserve(count);

    for (int i = 0; i < count; ++i) {
        courses.push_back(makeCourse(i));
    }

    if (shuffled) {
        std::mt19937 generator(42);
        std::shuffle(courses.begin(), courses.end(), generator);
    }

    return courses;
}

// Structure to hold the results of a benchmark test, including workload type, tree type, course count, tree height, and timing metrics.
struct BenchmarkResult {
    std::string workload;
    std::string treeType;
    int courseCount;
    int treeHeight;
    double insertionMs;
    double searchMs;
};

// Measure the performance of a tree data structure by inserting and searching for courses, returning the benchmark results.
template <typename Tree>
static BenchmarkResult measure(
    const std::vector<Course>& courses,
    const std::string& workload,
    const std::string& treeType
) {
    Tree tree;

    auto insertStart = Clock::now();

    for (const Course& course : courses) {
        if (!tree.insert(course)) {
            throw std::runtime_error("Benchmark insertion failed");
        }
    }

    auto insertEnd = Clock::now();

    if (tree.size() != courses.size()) {
        throw std::runtime_error("Incorrect tree size");
    }

    // Measure height outside the timed operations.
    int measuredHeight = tree.height();

    // Repeat searches to obtain a more measurable duration.
    constexpr int searchPasses = 20;
    std::size_t foundCount = 0;

    auto searchStart = Clock::now();

	// Perform multiple search passes to measure search performance.
    for (int pass = 0; pass < searchPasses; ++pass) {
        for (const Course& course : courses) {
            if (tree.search(course.courseNumber) != nullptr) {
                ++foundCount;
            }
        }
    }

    auto searchEnd = Clock::now();

	// Ensure that all searches were successful across all passes.
    if (foundCount != courses.size() * searchPasses) {
        throw std::runtime_error("Benchmark search failed");
    }

	// Calculate the duration of insertion operations in milliseconds.
    double insertionMs =
        std::chrono::duration<double, std::milli>(
            insertEnd - insertStart
        ).count();

	// Calculate the duration of search operations in milliseconds.
    double searchMs =
        std::chrono::duration<double, std::milli>(
            searchEnd - searchStart
        ).count();

	// Return the benchmark results encapsulated in a BenchmarkResult structure.
    return {workload, treeType, static_cast<int>(courses.size()), measuredHeight, insertionMs, searchMs};
}

// Print the benchmark result in a formatted table row
static void printResult(const BenchmarkResult& result) {
    std::cout
        << std::left
        << std::setw(12) << result.workload
        << std::setw(8) << result.treeType
        << std::right
        << std::setw(8) << result.courseCount
        << std::setw(9) << result.treeHeight
        << std::setw(15) << std::fixed << std::setprecision(3)
        << result.insertionMs
        << std::setw(15) << result.searchMs
        << '\n';
}

// Write the benchmark result to a CSV file
static void writeCsv(
    std::ofstream& output,
    const BenchmarkResult& result
) {
    output
        << result.workload << ','
        << result.treeType << ','
        << result.courseCount << ','
        << result.treeHeight << ','
        << result.insertionMs << ','
        << result.searchMs << '\n';
}

int main() {
	// Attempt to open the output CSV file and handle any exceptions that may occur
    try {
        std::ofstream output("benchmark_results.csv");

        if (!output.is_open()) {
            throw std::runtime_error(
                "Could not create benchmark_results.csv"
            );
        }

        output
            << "Workload,TreeType,CourseCount,TreeHeight,"
            << "InsertionMs,SearchMs\n";

        std::cout
            << std::left
            << std::setw(12) << "Workload"
            << std::setw(8) << "Tree"
            << std::right
            << std::setw(8) << "Courses"
            << std::setw(9) << "Height"
            << std::setw(15) << "Insert (ms)"
            << std::setw(15) << "Search (ms)"
            << '\n';

        const std::vector<int> sizes = { 1000, 3000, 5000 };

        for (int count : sizes) {
            for (bool shuffled : {false, true}) {
                std::string workload =
                    shuffled ? "Random" : "Sorted";

                std::vector<Course> courses =
                    makeCourses(count, shuffled);

                BenchmarkResult bst =
                    measure<SimpleBST>(
                        courses, workload, "BST"
                    );

                BenchmarkResult avl =
                    measure<AVLTree>(
                        courses, workload, "AVL"
                    );

                printResult(bst);
                printResult(avl);

                writeCsv(output, bst);
                writeCsv(output, avl);
            }
        }

        std::cout
            << "\nBenchmark complete. Results saved to "
            << "benchmark_results.csv\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Benchmark failed: "
            << error.what() << '\n';
        return 1;
    }

    return 0;
}
