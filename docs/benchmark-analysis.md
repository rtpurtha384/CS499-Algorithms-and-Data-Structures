# Comparative Performance Benchmark Analysis

[Return to README](../README.md)

## Methodology

The benchmark compares the shared AVL implementation with `SimpleBST.h`, a separate reference unbalanced BST rather than the original advising executable. `TreeBenchmarks.cpp` generates unique synthetic course identifiers at sizes 1,000, 3,000 and 5,000. Both trees receive corresponding sorted and fixed-seed randomized insertion workloads. The original eight-course dataset is used for functional regression, not scalability measurement.

Release builds measure insertion time and aggregate successful search time across 20 full lookup passes, in milliseconds. Tree height counts levels (a leaf has height one). Menu processing, CSV loading and interactive delays are excluded. Three historical runs each produced 12 records; timing values below are arithmetic means, and heights were consistent across runs.

## Historical results

The following tables contain the original three-run benchmark averages used in the instructor-reviewed enhancement narrative.

### Sorted Insertion Workload

| Records | BST Height | AVL Height | BST Insert (ms) | AVL Insert (ms) | BST Search (ms) | AVL Search (ms) |
|---:|---:|---:|---:|---:|---:|---:|
| 1,000 | 1,000 | 10 | 37.21 | 2.00 | 614.75 | 10.83 |
| 3,000 | 3,000 | 12 | 312.47 | 6.13 | 5,513.55 | 37.30 |
| 5,000 | 5,000 | 13 | 833.98 | 10.34 | 14,950.30 | 65.37 |

### Randomized Insertion Workload

| Records | BST Height | AVL Height | BST Insert (ms) | AVL Insert (ms) | BST Search (ms) | AVL Search (ms) |
|---:|---:|---:|---:|---:|---:|---:|
| 1,000 | 22 | 12 | 1.38 | 1.80 | 13.80 | 10.97 |
| 3,000 | 24 | 14 | 5.12 | 5.18 | 49.50 | 37.07 |
| 5,000 | 26 | 15 | 7.69 | 9.28 | 83.88 | 67.05 |

Raw evidence: [Run 1](../Tests/TreeBenchmarks/benchmark_results_test1.csv), [Run 2](../Tests/TreeBenchmarks/benchmark_results_test2.csv), [Run 3](../Tests/TreeBenchmarks/benchmark_results_test3.csv).

## Performance interpretation

Reduction (%) = (BST − AVL) / BST × 100. Timing speedup = BST time / AVL time. Negative reduction denotes additional AVL overhead. Calculations use the displayed rounded historical means.

### Sorted workload improvements

| Records | Height Reduction | Insertion Time Reduction | Search Time Reduction | Insertion Speedup | Search Speedup |
|---:|---:|---:|---:|---:|---:|
| 1,000 | 99.00% | 94.63% | 98.24% | 18.61x | 56.76x |
| 3,000 | 99.60% | 98.04% | 99.32% | 50.97x | 147.82x |
| 5,000 | 99.74% | 98.76% | 99.56% | 80.66x | 228.70x |

### Randomized workload improvements

| Records | Height Reduction | Insertion Time Reduction | Search Time Reduction |
|---:|---:|---:|---:|
| 1,000 | 45.45% | -30.43% | 20.51% |
| 3,000 | 41.67% | -1.17% | 25.11% |
| 5,000 | 42.31% | -20.68% | 20.06% |

Sorted insertion causes the reference BST height to equal the record count, whereas AVL height remains logarithmic. At 5,000 sorted records, AVL search is approximately 228.7 times as fast and insertion 80.7 times as fast. Randomized insertion produces a more favorable reference BST shape; AVL maintains lower height and search time but incurs insertion overhead in all three historical sizes. The observed trade-off supports AVL where predictable lookup performance is important, not a claim of universal superiority.

## Supplemental verification — December 4, 2026

A separate Release execution following repository restructuring completed with exit code zero and produced 12 result records in a temporary directory. The original historical CSVs were preserved.

| Workload | Records | Tree | Height | Insert (ms) | Search (ms) |
|---|---:|---|---:|---:|---:|
| Sorted | 1,000 | BST | 1,000 | 4.955 | 42.975 |
| Sorted | 1,000 | AVL | 10 | 0.212 | 1.536 |
| Random | 1,000 | BST | 22 | 0.174 | 2.570 |
| Random | 1,000 | AVL | 12 | 0.199 | 2.050 |
| Sorted | 3,000 | BST | 3,000 | 32.297 | 387.119 |
| Sorted | 3,000 | AVL | 12 | 0.758 | 5.461 |
| Random | 3,000 | BST | 24 | 0.707 | 9.060 |
| Random | 3,000 | AVL | 14 | 0.742 | 6.252 |
| Sorted | 5,000 | BST | 5,000 | 85.801 | 1,074.905 |
| Sorted | 5,000 | AVL | 13 | 1.145 | 9.531 |
| Random | 5,000 | BST | 26 | 0.902 | 14.996 |
| Random | 5,000 | AVL | 15 | 1.178 | 11.745 |

The supplemental run reproduced historical tree heights and the general performance trends. Its lower absolute times have no independently established cause; no new algorithmic optimization was introduced during restructuring. These results are excluded from the historical averages.

## Reproduce the benchmark

Follow the environment and clone instructions in the [README](../README.md). To reproduce the exact technical snapshot, use `git switch --detach enhancement-v1.0`. Open [TreeBenchmarks.sln](../Tests/TreeBenchmarks/TreeBenchmarks.sln), select Release / x64 and rebuild. From the repository root, run the following to preserve historical evidence:

```powershell
$benchmarkExe = (
    Resolve-Path ".\Tests\TreeBenchmarks\x64\Release\TreeBenchmarks.exe"
).Path

$benchmarkRun = Join-Path $env:TEMP (
    "CS499-Benchmark-" +
    [guid]::NewGuid().ToString()
)

New-Item -ItemType Directory -Path $benchmarkRun

Push-Location $benchmarkRun

try {
    & $benchmarkExe

    Write-Host "Exit code: $LASTEXITCODE"

    Get-ChildItem -File
}
finally {
    Pop-Location
}

Write-Host "Benchmark results directory: $benchmarkRun"
```

Expect `benchmark_results.csv`, 12 result records and exit code zero. If the executable location differs, locate it and adjust the path. Compare structural results before interpreting timing differences.

## Limitations

Three repetitions and one fixed-seed randomized sequence do not establish statistical confidence across arbitrary workloads. Timing depends on compiler settings, hardware and system activity. Deletion, unsuccessful search, memory consumption, concurrency and end-to-end application latency were not measured. Future evaluation could use more seeds and repetitions, controlled environments, dispersion statistics and additional operation metrics.

[Benchmark source](../Tests/TreeBenchmarks/TreeBenchmarks.cpp) · [Reference BST](../Tests/TreeBenchmarks/SimpleBST.h) · [Algorithm Design](algorithm-design.md)
