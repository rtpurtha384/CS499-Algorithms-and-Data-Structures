# Enhancement Summary

[Return to README](../README.md)

## Purpose and scope

The ABCU Advising Program was developed for CS 300 in December 2025 and enhanced for CS 499 in 2026. It was selected to demonstrate how algorithmic design can improve an existing computing solution without changing its original functional purpose. The original unbalanced BST was replaced by an AVL tree to address insertion-order-dependent performance. The enhancement also separated the tree and course model from the application, improved CSV parsing and introduced dedicated verification projects.

## Objectives and results

| Objective | Evidence |
|---|---|
| Improve worst-case structural efficiency | AVL height management and rotations |
| Preserve advising functionality | Original dataset, ordered listing, course and prerequisite lookup |
| Extend data structure operations | Duplicate rejection and AVL-compatible deletion |
| Evaluate correctness and performance | Automated assertions, regression checks and comparative benchmarks |
| Support reproducibility | Versioned source snapshots, project configurations and preserved CSV evidence |

The detailed implementation is described in [Algorithm Design](algorithm-design.md), measured results in [Benchmark Analysis](benchmark-analysis.md), and verification evidence in [Testing and Verification](testing-and-verification.md).

## Development reflection

The enhancement connected theoretical complexity with practical implementation and evaluation. Height tracking, rotations and deletion required careful preservation of structural invariants. Incremental tests helped isolate algorithm defects from application integration issues. Consolidating duplicate test helpers and correcting switch-case scope issues reinforced the importance of debugging and regression verification.

The original plan evolved to include deletion and broader structural tests. Synthetic workloads, execution times and tree heights replaced the proposed small-dataset comparison and direct comparison counts. This provided more meaningful evidence of structural degeneration while leaving comparison counts outside the measured scope. Randomized insertion overhead reinforced that a stronger worst-case guarantee does not imply faster execution for every workload.

## Instructor feedback and response

The instructor recognized AVL height tracking, balance factors, single and double rotations, preservation of advising functionality, deletion and improved CSV parsing. Feedback particularly emphasized the 5,000-record sorted workload (height 5,000 versus 13 and search time 14,950.30 versus 65.37 ms), three-run averages, automated tests, seven manual checks, recognition of trade-offs and alignment with Outcome Three.

No additional technical revisions were identified as necessary in the received feedback. The instructor-reviewed implementation was preserved. Subsequent work standardized repository organization, updated relative project references, verified source integrity and prepared technical archives and professional documentation. This was presentation and reproducibility work, not a new algorithmic optimization. Feedback is summarized rather than quoted verbatim.

## Course outcome alignment

| Course Outcome | Alignment | Supporting Evidence |
|---|---|---|
| Outcome One — Collaborative Environments | Supporting | Reproducible technical artifacts, review materials, and documented engineering decisions |
| Outcome Two — Professional Communication | Supporting | Enhancement narrative, benchmark analysis, technical documentation, and code review |
| Outcome Three — Algorithmic Design and Evaluation | Primary | AVL implementation, complexity analysis, correctness testing, and measured trade-offs |
| Outcome Four — Computing Techniques and Tools | Supporting | C++ development, Visual Studio, automated testing, debugging, and version control |
| Outcome Five — Security Mindset | Limited Supporting | Identifier validation, duplicate handling, and structural data integrity |

Outcome Three is the primary contribution: design, implementation and evaluation of an algorithmic solution with explicit trade-offs. Outcome Four is supported by modular C++ development, debugging, Visual Studio and iterative verification. Outcome Two is supported by the narrative, code review and technical communication. Outcome One is supported by reproducible review materials, not evidence of actual team development. Outcome Five receives limited support through input handling and structural integrity; comprehensive security evidence belongs primarily to the other enhancements.

## Professional competencies

For Software Quality Engineering, the project demonstrates boundary and structural testing, regression prevention, defect investigation, performance evaluation and evidence preservation. For DevOps Engineering, it demonstrates version control, tagged releases, reproducible project configurations, artifact management and repository hygiene. Independently executable test and benchmark projects provide a foundation for future CI workflows, but no CI/CD pipeline is claimed.

The project complements the Android Event Tracking Application (software architecture and authentication) and Animal Shelter Dashboard (database optimization and security). Together they support the broader capstone outcomes and my professional interests in DevOps Engineering and Software Quality Engineering.

[Professional ePortfolio](https://rtpurtha384.github.io/)
