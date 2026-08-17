# B+ Tree Implementation

A C++17 implementation of a B+ Tree supporting insertion, search, deletion, and efficient range queries using linked leaf nodes.

## Features

- B+ Tree insertion, search, and deletion
- Efficient range search using linked leaf nodes
- File-backed record storage
- Configurable internal and leaf node capacities
- Hierarchical and sequential tree visualization
- Range-query performance benchmarking
- CMake-based build system

## Project Structure

    ├── include/bptree/      # B+ Tree interface
    ├── src/                 # Core implementation
    ├── benchmark/           # Performance benchmark
    ├── tests/               # Test suite
    ├── DBFiles/             # Runtime record storage
    ├── img/                 # Demo assets
    └── CMakeLists.txt       # Build configuration

## Requirements

- C++17 compatible compiler
- CMake 3.15+

## Build

    cmake -S . -B build
    cmake --build build

## Run

Launch the interactive database demo:

    ./build/bptree_demo

Available operations:

    1. Insert
    2. Search
    3. Print Tree
    4. Delete Key
    5. Range Search
    6. Exit

Records are stored as files inside the `DBFiles/` directory.

## Range Search

Range queries locate the first relevant leaf and then traverse linked leaf nodes using `ptr2next`, avoiding repeated root-to-leaf traversal.

**Complexity:** `O(log N + K)`

## Performance Benchmark

Run:

    ./build/bptree_benchmark

The benchmark compares independent tree traversal against linked-leaf traversal for range queries.

| Records | Baseline (ms) | Optimized (ms) | Improvement |
|--------:|--------------:|---------------:|------------:|
| 1,000   | 0.221 | 0.005 | 97.89% |
| 5,000   | 0.674 | 0.011 | 98.42% |
| 10,000  | 1.216 | 0.017 | 98.60% |
| 50,000  | 5.857 | 0.080 | 98.63% |
| 100,000 | 12.225 | 0.160 | 98.69% |

**Average improvement: 98.45%**

**Correctness check: PASS**

> Benchmark results were measured locally and may vary depending on hardware and system load.

## Complexity

| Operation | Complexity |
|---|---|
| Search | `O(log N)` |
| Insert | `O(log N)` |
| Delete | `O(log N)` |
| Range Search | `O(log N + K)` |
