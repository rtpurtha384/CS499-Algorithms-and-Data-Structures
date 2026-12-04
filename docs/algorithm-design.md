# Algorithm Design and Data Structure Architecture

[Return to README](../README.md)

## Design problem and selection

The original unbalanced BST supports ordered course listing and lookup, but ascending insertion can produce a chain of n nodes. AVL balancing preserves the ordering relationship while bounding the height logarithmically. The alternatives below are conceptual design comparisons, not separately benchmarked implementations.

| Data Structure | Search | Insertion | Ordered Traversal | Design Considerations |
|---|---|---|---|---|
| Unbalanced BST | O(n) worst case | O(n) worst case | O(n) | Simple implementation but sensitive to insertion order |
| AVL Tree | O(log n) worst case | O(log n) worst case | O(n) | Strict balancing with additional maintenance overhead |
| Red-Black Tree | O(log n) worst case | O(log n) worst case | O(n) | Less restrictive balancing with different update trade-offs |
| Hash Table | O(1) average case | O(1) average case | Not inherently ordered | Efficient direct lookup but requires additional processing for ordered output |
| Sorted Vector | O(log n) search | O(n) worst case | O(n) | Efficient indexed access but potentially expensive insertion and deletion |

## Architecture

```mermaid
flowchart TD
    CSV[Course CSV] --> APP[ProjectTwo.cpp]
    APP --> AVL[AVLTree interface and implementation]
    AVL --> COURSE[Course data model]
    TEST[AVLTreeTests] --> AVL
    BENCH[TreeBenchmarks] --> AVL
    BENCH --> BST[SimpleBST reference]
```

The application owns menu interaction, identifier normalization, CSV loading and presentation. `Course.h` defines the record model. `AVLTree.h` exposes the tree interface; `AVLTree.cpp` implements structural operations. Tests and benchmarks exercise the shared AVL implementation independently of the console application.

## Structural invariants

The left subtree contains smaller identifiers and the right subtree larger identifiers. Empty subtrees have height zero; a leaf has height one. Each node maintains its height and balance factor:

```text
height(node) = 1 + max(height(left), height(right))
balance = height(left) - height(right)
-1 <= balance <= 1
```

Unique identifiers, correct node counts, ordered traversal and consistent heights must be preserved during updates.

## Rotations

| Case | Example insertion order | Correction |
|---|---|---|
| Left-left | 30, 20, 10 | Right rotation |
| Right-right | 10, 20, 30 | Left rotation |
| Left-right | 30, 10, 20 | Left rotation on child, then right rotation |
| Right-left | 10, 30, 20 | Right rotation on child, then left rotation |

All four examples produce the same balanced three-node structure:

```mermaid
flowchart TD
    A[20] --> B[10]
    A --> C[30]
```

Rotations preserve the in-order sequence and require height updates for affected nodes.

## Insertion and deletion

The following pseudocode describes the algorithms conceptually rather than reproducing the exact C++ interfaces.

```text
INSERT(node, course):

    IF node is empty:
        RETURN new node containing course

    IF course identifier is smaller than node identifier:
        node.left = INSERT(node.left, course)

    ELSE IF course identifier is greater than node identifier:
        node.right = INSERT(node.right, course)

    ELSE:
        Reject duplicate identifier
        RETURN node

    Update node height

    RETURN REBALANCE(node)
```

```text
DELETE(node, identifier):

    IF node is empty:
        RETURN empty subtree

    IF identifier is smaller than node identifier:
        node.left = DELETE(node.left, identifier)

    ELSE IF identifier is greater than node identifier:
        node.right = DELETE(node.right, identifier)

    ELSE:

        IF node has no children:
            Remove node
            RETURN empty subtree

        ELSE IF node has one child:
            Replace node with remaining child

        ELSE:
            Select an ordered replacement record
            Replace current record
            Remove replacement record from its original position

    Update node height

    RETURN REBALANCE(node)
```

Empty and duplicate identifiers are rejected by the insertion interface. Deletion handles leaf, one-child and two-child nodes, and restores balance while unwinding recursion. A missing identifier leaves the existing records unchanged. Deletion is a data structure capability, not an additional advising menu option.

## Search, traversal and CSV integration

Search follows the ordering relationship until the identifier is found or the subtree is empty. In-order traversal visits left subtree, current record and right subtree, preserving the ascending course list. CSV parsing uses string streams and handles empty prerequisite fields. The original dataset remains unchanged.

## Complexity and trade-offs

| Operation | Unbalanced BST Worst Case | AVL Tree Worst Case |
|---|---|---|
| Search | O(n) | O(log n) |
| Insertion | O(n) | O(log n) |
| Deletion | O(n) | O(log n) |
| In-Order Traversal | O(n) | O(n) |
| Individual Rotation | Not applicable | O(1) |
| Tree Height | O(n) | O(log n) |

Both trees require O(n) record storage; AVL adds height metadata per node. Recursive operations use stack space proportional to tree height. Complexity assumes bounded key comparison costs. AVL provides predictable worst-case behavior but requires height maintenance and rotations, which may increase update costs when a conventional BST is already reasonably balanced.

See [Benchmark Analysis](benchmark-analysis.md) for measured trade-offs and [Testing and Verification](testing-and-verification.md) for structural correctness evidence.

## Source references

[Application](../ProjectTwo.cpp) · [Course model](../Course.h) · [AVL interface](../AVLTree.h) · [AVL implementation](../AVLTree.cpp)
