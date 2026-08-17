#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

#include "bptree/bptree.hpp"

using namespace std;
using namespace bptree;

using Clock = chrono::steady_clock;
using Microseconds = chrono::duration<double, micro>;
class NullBuffer : public streambuf {
public:
    int overflow(int c) override {
        return c;
    }
};


// ------------------------------------------------------------
// Baseline range query
// ------------------------------------------------------------
// Performs an independent B+ Tree traversal for every key.
// Complexity: O(K log N)
// ------------------------------------------------------------
size_t baselineRangeQuery(
    BPTree* tree,
    int lowerKey,
    int upperKey
) {
    Node* root = tree->getRoot();

    if (root == nullptr || lowerKey > upperKey) {
        return 0;
    }

    size_t resultCount = 0;

    for (int key = lowerKey; key <= upperKey; ++key) {

        Node* cursor = root;

        while (!cursor->isLeaf) {
            int idx = upper_bound(
                cursor->keys.begin(),
                cursor->keys.end(),
                key
            ) - cursor->keys.begin();

            cursor = cursor->ptr2TreeOrData.ptr2Tree[idx];
        }

        int idx = lower_bound(
            cursor->keys.begin(),
            cursor->keys.end(),
            key
        ) - cursor->keys.begin();

        if (idx < static_cast<int>(cursor->keys.size()) &&
            cursor->keys[idx] == key) {
            ++resultCount;
        }
    }

    return resultCount;
}


// ------------------------------------------------------------
// Optimized range query
// ------------------------------------------------------------
// Locates the first relevant leaf once and then traverses
// the linked leaf nodes using ptr2next.
//
// Complexity: O(log N + K)
// ------------------------------------------------------------
size_t optimizedRangeQuery(
    BPTree* tree,
    int lowerKey,
    int upperKey
) {
    Node* root = tree->getRoot();

    if (root == nullptr || lowerKey > upperKey) {
        return 0;
    }

    Node* cursor = root;

    // Locate the leaf containing the lower bound.
    while (!cursor->isLeaf) {
        int idx = upper_bound(
            cursor->keys.begin(),
            cursor->keys.end(),
            lowerKey
        ) - cursor->keys.begin();

        cursor = cursor->ptr2TreeOrData.ptr2Tree[idx];
    }

    size_t resultCount = 0;

    // Traverse linked leaves.
    while (cursor != nullptr) {

        for (int key : cursor->keys) {

            if (key > upperKey) {
                return resultCount;
            }

            if (key >= lowerKey) {
                ++resultCount;
            }
        }

        cursor = cursor->ptr2next;
    }

    return resultCount;
}


// ------------------------------------------------------------
// Build test tree
// ------------------------------------------------------------
BPTree* buildTree(int numberOfRecords) {

    constexpr int INTERNAL_DEGREE = 32;
    constexpr int LEAF_DEGREE = 32;

    BPTree* tree = new BPTree(
        INTERNAL_DEGREE,
        LEAF_DEGREE
    );

    NullBuffer nullBuffer;
    streambuf* originalBuffer = cout.rdbuf(&nullBuffer);

    for (int key = 1; key <= numberOfRecords; ++key) {
        tree->insert(key, nullptr);
    }

    cout.rdbuf(originalBuffer);

    return tree;
}


// ------------------------------------------------------------
// Measure median latency
// ------------------------------------------------------------
template <typename Function>
double measureMicroseconds(
    Function function,
    int warmupIterations = 5,
    int measuredIterations = 30
) {

    // Warm-up runs.
    for (int i = 0; i < warmupIterations; ++i) {
        volatile size_t result = function();
        (void)result;
    }

    vector<double> timings;
    timings.reserve(measuredIterations);

    // Measured runs.
    for (int i = 0; i < measuredIterations; ++i) {

        auto start = Clock::now();

        volatile size_t result = function();
        (void)result;

        auto end = Clock::now();

        timings.push_back(
            Microseconds(end - start).count()
        );
    }

    sort(timings.begin(), timings.end());

    // Median is more stable than a single measurement.
    return timings[timings.size() / 2];
}


// ------------------------------------------------------------
// Main benchmark
// ------------------------------------------------------------
int main() {

    const vector<int> datasetSizes = {
        1000,
        5000,
        10000,
        50000,
        100000
    };

    cout << "\n";
    cout << "===============================================================\n";
    cout << "              B+ TREE RANGE QUERY BENCHMARK\n";
    cout << "===============================================================\n\n";

    cout << left
         << setw(12) << "Records"
         << setw(20) << "Baseline (ms)"
         << setw(20) << "Optimized (ms)"
         << setw(15) << "Improvement"
         << "\n";

    cout << "---------------------------------------------------------------\n";

    double totalImprovement = 0.0;
    int benchmarkCount = 0;

    for (int size : datasetSizes) {

        BPTree* tree = buildTree(size);

        // Query the middle 25% of the dataset.
        int lowerKey = size / 4;
        int upperKey = size / 2;

        // Verify both implementations return the same
        // number of matching records.
        size_t baselineCount =
            baselineRangeQuery(
                tree,
                lowerKey,
                upperKey
            );

        size_t optimizedCount =
            optimizedRangeQuery(
                tree,
                lowerKey,
                upperKey
            );

        if (baselineCount != optimizedCount) {

            cerr << "ERROR: Result mismatch for "
                 << size << " records.\n";

            cerr << "Baseline result count: "
                 << baselineCount << "\n";

            cerr << "Optimized result count: "
                 << optimizedCount << "\n";

            delete tree;
            return 1;
        }

        double baselineTime =
            measureMicroseconds(
                [&]() {
                    return baselineRangeQuery(
                        tree,
                        lowerKey,
                        upperKey
                    );
                }
            );

        double optimizedTime =
            measureMicroseconds(
                [&]() {
                    return optimizedRangeQuery(
                        tree,
                        lowerKey,
                        upperKey
                    );
                }
            );

        double improvement =
            ((baselineTime - optimizedTime)
             / baselineTime) * 100.0;

        totalImprovement += improvement;
        ++benchmarkCount;

        cout << left
             << setw(12) << size
             << setw(20) << fixed << setprecision(3)
             << baselineTime / 1000.0
             << setw(20)
             << optimizedTime / 1000.0
             << setw(15)
             << setprecision(2)
             << improvement
             << "%\n";

        delete tree;
    }

    cout << "---------------------------------------------------------------\n";

    double averageImprovement =
        totalImprovement / benchmarkCount;

    cout << "Average improvement: "
         << fixed
         << setprecision(2)
         << averageImprovement
         << "%\n";

    cout << "Correctness check: PASS\n";

    cout << "===============================================================\n";

    return 0;
}