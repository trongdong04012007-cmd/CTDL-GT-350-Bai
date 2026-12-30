#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <vector>

struct HeapNode {
    int value;
    size_t runIdx;
    size_t elemIdx;

    HeapNode(int v, size_t r, size_t e) : value(v), runIdx(r), elemIdx(e) {}
};

struct CompareNode {
    bool operator()(const HeapNode& a, const HeapNode& b) const {
        return a.value > b.value;
    }
};

// Tron mot nhom cac run da sap xep [startRun, endRun) bang Min-Heap
static std::vector<int> mergeRunGroup(const std::vector<std::vector<int> >& runs,
                                      size_t startRun,
                                      size_t endRun) {
    std::priority_queue<HeapNode, std::vector<HeapNode>, CompareNode> minHeap;
    size_t totalSize = 0;

    for (size_t i = startRun; i < endRun; ++i) {
        totalSize += runs[i].size();
        if (!runs[i].empty()) {
            minHeap.push(HeapNode(runs[i][0], i, 0));
        }
    }

    std::vector<int> merged;
    merged.reserve(totalSize);

    while (!minHeap.empty()) {
        HeapNode top = minHeap.top();
        minHeap.pop();
        merged.push_back(top.value);

        size_t nextIdx = top.elemIdx + 1;
        if (nextIdx < runs[top.runIdx].size()) {
            minHeap.push(HeapNode(runs[top.runIdx][nextIdx], top.runIdx, nextIdx));
        }
    }

    return merged;
}

// Mo phong External Merge Sort voi gioi han bo nho RAM toi da ramCapacity phan tu
std::vector<int> externalMergeSort(const std::vector<int>& input, size_t ramCapacity) {
    if (input.size() <= 1) {
        return input;
    }

    size_t chunkLimit = (ramCapacity < 2) ? 2 : ramCapacity;

    // Pha 1: Chia du lieu thanh cac run kich thuoc <= chunkLimit, sap xep tung run trong RAM
    std::vector<std::vector<int> > runs;
    for (size_t i = 0; i < input.size(); i += chunkLimit) {
        size_t end = std::min(i + chunkLimit, input.size());
        std::vector<int> chunk(input.begin() + static_cast<std::ptrdiff_t>(i),
                               input.begin() + static_cast<std::ptrdiff_t>(end));
        std::sort(chunk.begin(), chunk.end());
        runs.push_back(chunk);
    }

    // Pha 2: Tron K-duong nhieu luot bang Min-Heap (moi luot tron toi da kWays run)
    size_t kWays = chunkLimit;
    while (runs.size() > 1) {
        std::vector<std::vector<int> > nextRuns;
        for (size_t i = 0; i < runs.size(); i += kWays) {
            size_t end = std::min(i + kWays, runs.size());
            nextRuns.push_back(mergeRunGroup(runs, i, end));
        }
        runs.swap(nextRuns);
    }

    return runs[0];
}

static void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Du lieu 12 phan tu, ramCapacity = 3 (4 runs -> tron 3-duong nhieu luot)
    {
        std::vector<int> input{35, 12, 43, 8, 51, 20, 3, 29, 17, 40, 6, 25};
        size_t ramCapacity = 3;
        std::vector<int> expected{3, 6, 8, 12, 17, 20, 25, 29, 35, 40, 43, 51};
        std::vector<int> output = externalMergeSort(input, ramCapacity);

        std::cout << "Test 1\nInput: ";
        printVector(input);
        std::cout << ", ramCapacity = " << ramCapacity << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Mang co so am, so 0 va gia tri trung lap voi ramCapacity = 4
    {
        std::vector<int> input{9, 9, -3, 5, -3, 0, -10, 4, 4, 1};
        size_t ramCapacity = 4;
        std::vector<int> expected{-10, -3, -3, 0, 1, 4, 4, 5, 9, 9};
        std::vector<int> output = externalMergeSort(input, ramCapacity);

        std::cout << "Test 2\nInput: ";
        printVector(input);
        std::cout << ", ramCapacity = " << ramCapacity << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien (mang rong, 1 phan tu, va ramCapacity >= N)
    {
        std::vector<int> input{4, 2, 7, 1};
        size_t ramCapacity = 10;
        std::vector<int> expected{1, 2, 4, 7};
        std::vector<int> output = externalMergeSort(input, ramCapacity);

        std::cout << "Test 3\nInput: ";
        printVector(input);
        std::cout << ", ramCapacity = " << ramCapacity << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);

        std::vector<int> emptyVec;
        assert(externalMergeSort(emptyVec, 3).empty());

        std::vector<int> single{42};
        std::vector<int> expectedSingle{42};
        assert(externalMergeSort(single, 2) == expectedSingle);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
