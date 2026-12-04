# Testing and Verification

[Return to README](../README.md)

## Verification strategy

The enhancement uses assertion-based tests of the shared AVL implementation, manual application regression, comparative benchmarks and source integrity checks. Automated tests are run in Debug / x64 with assertions enabled; performance benchmarks use Release / x64. The results below describe completed development and restructuring verification, not a new test execution.

## Automated correctness

| Scenario | Expected behavior verified |
|---|---|
| LL, RR, LR, RL rotations | Three nodes, height two, balanced structure, sorted traversal and successful lookup |
| Empty tree | Zero size and height; missing search returns no record |
| Empty and duplicate identifiers | Rejected without unintended growth |
| 1,000 ordered inserts | Balanced structure, height at most 11, correct size and ascending traversal |
| Search | Existing and missing identifiers handled correctly |
| Leaf, one-child, two-child deletion | Target removed, remaining records and balance preserved |
| Missing deletion | Existing records unaffected |
| Rebalancing and repeated deletion | Balance maintained; final empty-tree state after repeated removal |

The documented automated execution completed without assertion failures. These are verification categories, not a formal test count or coverage percentage. See [AVLTreeTests.cpp](../Tests/AVLTreeTests/AVLTreeTests.cpp) for the executable assertions.

## Application regression

The seven historical manual checks passed during development and regression was repeated after removal of the obsolete BST implementation. Use this table as a reproduction checklist with the original CSV dataset.

| Scenario | Expected result | Historical result |
|---|---|---|
| Load dataset | Eight courses loaded | Passed |
| List courses | Ascending identifier order | Passed |
| Search CSCI300 | Correct course displayed | Passed |
| View prerequisites | CSCI200 and MATH201 | Passed |
| Search csci300 | Correct course retrieved | Passed |
| Search CSCI999 | Missing course handled | Passed |
| Exit | Normal termination | Passed |

## Development defects and corrections

Duplicate test helper definitions were consolidated; switch-case initialization scope issues were corrected using block scopes; obsolete BST code was removed after AVL integration and followed by regression testing. These activities illustrate incremental verification rather than a claim of defect-free software.

## Post-restructuring verification

After restructuring, the application, automated tests and benchmark projects were rebuilt and verified. The reported checklists covered nine application, nine automated verification and eight benchmark checks; these are checklist counts, not individual automated test counts. No assertion failures were reported. The benchmark completed normally and preserved historical CSVs.

## Source and repository integrity

| Check | Recorded result |
|---|---|
| Original application files | 5/5 matching SHA-256 hashes |
| Enhanced application files | 8/8 matching SHA-256 hashes |
| Test and benchmark files | 5 byte-identical; 7 matched expected text after 11 relative path substitutions |
| Historical CSVs | 3/3 matching SHA-256 hashes |
| Generated development files | None found in inspected tracked history patterns |
| Technical version relationship | Baseline is ancestor of enhancement; local and remote refs matched |

The seven modified test/benchmark files required only relative path changes from `../../Enhancement/` to `../../` (and corresponding Windows-style paths). Hash checks apply to imported working copies; Git line-ending normalization may change exported bytes.

| Version | Branch | Commit | Tag |
|---|---|---|---|
| Original | `main` | `4e0f056` | `baseline-v1.0` |
| Enhanced | `cs499-enhancement` | `84a1ac8` | `enhancement-v1.0` |

The reconstructed import history preserves technical snapshots rather than the full original development chronology. The source archives were inspected for expected contents: original 6 files (9,098 bytes), enhanced 21 files (23,081 bytes). These sizes refer to the locally generated Git archives, not necessarily GitHub-generated downloads. See [Benchmark Analysis](benchmark-analysis.md) for the supplemental execution results.

## Reproduce verification

Use the prerequisites and clone instructions in the [README](../README.md). Open [AVLTreeTests.sln](../Tests/AVLTreeTests/AVLTreeTests.sln), select Debug / x64, ensure assertions are enabled and rebuild. From the repository root:

```powershell
Get-ChildItem .\Tests\AVLTreeTests -Recurse -Filter AVLTreeTests.exe
& ".\Tests\AVLTreeTests\x64\Debug\AVLTreeTests.exe"
Write-Host "Test exit code: $LASTEXITCODE"
```

Adjust the executable path if the build output differs. Inspect completion messages and verify exit code zero with no assertion failures. If a test fails, investigate the assertion, correct the defect, rebuild and rerun the complete suite plus relevant regression checks.

For application regression, rebuild `ProjectTwo.sln` in Debug / x64, load the original dataset and execute the seven scenarios above. Also check invalid menu input. For performance verification, follow the [benchmark reproduction procedure](benchmark-analysis.md#reproduce-the-benchmark).

## Limitations and future verification

No formal coverage measurement, exhaustive operation sequences, memory sanitizer results, comprehensive adversarial testing or cross-platform verification are claimed. Assertions must remain enabled. Future work could introduce a dedicated C++ test framework, independent invariant checks, randomized operation sequences, static analysis, sanitizers and CI build/test automation. No CI/CD pipeline is currently implemented.
