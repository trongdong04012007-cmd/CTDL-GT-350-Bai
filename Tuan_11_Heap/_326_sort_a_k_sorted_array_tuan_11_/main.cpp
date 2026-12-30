#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

// Sap xep mang gan dung (K-Sorted Array): moi phan tu cach vi tri dung toi da K buoc.
// Dung Min-Heap kich thuoc K + 1 trong thoi gian O(N log K).
std::vector<int> sortKSortedArray(std::vector<int> arr, int k) {
    int n = static_cast<int>(arr.size());
    if (n <= 1 || k <= 0) {
        return arr;
    }

    std::priority_queue<int, std::vector<int>, std::greater<int> > minHeap;
    int initialCount = std::min(n, k + 1);
    for (int i = 0; i < initialCount; ++i) {
        minHeap.push(arr[i]);
    }

    int writeIdx = 0;
    for (int i = initialCount; i < n; ++i) {
        arr[writeIdx++] = minHeap.top();
        minHeap.pop();
        minHeap.push(arr[i]);
    }

    while (!minHeap.empty()) {
        arr[writeIdx++] = minHeap.top();
        minHeap.pop();
    }
    return arr;
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void runTest(const char* name, const std::vector<int>& arr, int k, const std::vector<int>& expected) {
    std::vector<int> output = sortKSortedArray(arr, k);
    std::cout << name << " | Input = "; printVec(arr);
    std::cout << ", K = " << k << " | Output = "; printVec(output);
    std::cout << " | Expected = "; printVec(expected);
    std::cout << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Mang gan dung K = 2 chuan
    runTest("Test 1", {1, 4, 5, 2, 3, 7, 8, 6, 10, 9}, 2, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    // Test 2: Truong hop bien: K = 0, K >= N, mang rong, mang 1 phan tu
    runTest("Test 2a (K = 0)", {1, 2, 3, 4}, 0, {1, 2, 3, 4});
    runTest("Test 2b (K >= N)", {5, 1, 4, 2, 3}, 10, {1, 2, 3, 4, 5});
    runTest("Test 2c (empty)", {}, 3, {});
    runTest("Test 2d (single)", {7}, 2, {7});

    // Test 3: So am va gia tri trung lap
    runTest("Test 3 (negatives & duplicates)", {-1, -5, -3, 2, 0, 2}, 2, {-5, -3, -1, 0, 2, 2});

    std::cout << "All tests passed!\n";
    return 0;
}
