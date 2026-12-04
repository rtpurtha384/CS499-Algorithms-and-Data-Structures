# CS 499 Capstone — Algorithms and Data Structures

## ABCU Advising Program: AVL Tree Enhancement

Developed originally for CS 300 at Southern New Hampshire University in December 2025, this C++ console application loads course records from CSV, lists courses in ascending identifier order, and retrieves course details and prerequisites. The 2026 capstone enhancement replaces its unbalanced binary search tree (BST) with an AVL self-balancing tree while preserving the advising workflow.

## Key accomplishments

- Modular AVL implementation with height tracking, four rotation cases, duplicate rejection and deletion with rebalancing.
- Improved CSV parsing and preservation of the original eight-course dataset.
- Dedicated automated correctness tests and comparative benchmark projects.
- Instructor-reviewed implementation preserved in versioned technical snapshots.

## Performance highlights

Historical three-run averages for 5,000 sorted synthetic records:

| Metric | Reference BST | AVL | Reduction |
|---|---:|---:|---:|
| Tree height | 5,000 | 13 | 99.74% |
| Insertion | 833.98 ms | 10.34 ms | 98.76% |
| Search | 14,950.30 ms | 65.37 ms | 99.56% |

Search timing covers 20 full successful lookup passes, not one lookup. The benchmark uses a separate reference BST, not the original application executable. AVL insertion was slower under randomized workloads, demonstrating the cost of balancing. See [Benchmark Analysis](docs/benchmark-analysis.md) for all results and limitations.

## Repository guide

| Location | Purpose |
|---|---|
| [ProjectTwo.cpp](ProjectTwo.cpp) | Advising workflow and CSV processing |
| [AVLTree.h](AVLTree.h), [AVLTree.cpp](AVLTree.cpp) | AVL interface and implementation |
| [Course.h](Course.h) | Course data model |
| [Tests/AVLTreeTests](Tests/AVLTreeTests) | Automated correctness tests |
| [Tests/TreeBenchmarks](Tests/TreeBenchmarks) | Comparative benchmarks and historical CSV evidence |
| [Algorithm Design](docs/algorithm-design.md) | Architecture, operations, complexity and design trade-offs |
| [Benchmark Analysis](docs/benchmark-analysis.md) | Methodology, results and reproduction |
| [Testing and Verification](docs/testing-and-verification.md) | Correctness, regression and repository integrity |
| [Enhancement Summary](docs/enhancement-summary.md) | Instructor feedback, reflection, course outcomes and professional skills |

## Getting started

Requirements: Windows, Visual Studio with Desktop development with C++, MSVC v143 and a compatible Windows SDK; Git for cloning.

```powershell
git clone https://github.com/rtpurtha384/CS499-Algorithms-and-Data-Structures.git
Set-Location .\CS499-Algorithms-and-Data-Structures
git switch cs499-enhancement
```

Open `ProjectTwo.sln`, select Debug / x64, rebuild the solution and run with Ctrl+F5. Load `CS 300 ABCU_Advising_Program_Input.csv` (provide its full path if needed), then use the course listing and lookup menu options.

For automated tests, open `Tests/AVLTreeTests/AVLTreeTests.sln` in Debug / x64 with assertions enabled. For benchmarks, use `Tests/TreeBenchmarks/TreeBenchmarks.sln` in Release / x64 and follow the [safe execution instructions](docs/benchmark-analysis.md#reproduce-the-benchmark) to avoid overwriting historical evidence.

## Technical versions

| Version | Branch | Tag |
|---|---|---|
| Original | `main` | `baseline-v1.0` |
| Enhanced | `cs499-enhancement` | `enhancement-v1.0` |

The enhancement branch is the default branch. The tags identify the technical snapshots independently of subsequent documentation changes.

- [Original source ZIP](https://github.com/rtpurtha384/CS499-Algorithms-and-Data-Structures/archive/refs/tags/baseline-v1.0.zip)
- [Enhanced source ZIP](https://github.com/rtpurtha384/CS499-Algorithms-and-Data-Structures/archive/refs/tags/enhancement-v1.0.zip)

## Professional context

This project primarily demonstrates CS 499 Outcome Three: algorithmic design and evaluation. Its automated verification, performance analysis and reproducible source organization support my interests in Software Quality Engineering and DevOps Engineering. See the [Enhancement Summary](docs/enhancement-summary.md) for full outcome alignment and future development opportunities.

**Author:** Richard Purtha | [Professional ePortfolio](https://rtpurtha384.github.io/)
