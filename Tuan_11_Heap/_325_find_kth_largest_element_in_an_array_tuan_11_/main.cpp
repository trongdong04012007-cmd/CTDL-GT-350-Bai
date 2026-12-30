#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

// Tim phan tu lon thu K trong mang bang Min-Heap kich thuoc toi da K.
// Do phuc tap thoi gian: O(N log K), khong gian phu: O(K).
int findKthLargest(const std::vector<int>& nums, int k) {
    assert(k >= 1 && k <= static_cast<int>(nums.size()));
    std::priority_queue<int, std::vector<int>, std::greater<int> > minHeap;

    for (size_t i = 0; i < nums.size(); ++i) {
        minHeap.push(nums[i]);
        if (static_cast<int>(minHeap.size()) > k) {
            minHeap.pop();
        }
    }
    return minHeap.top();
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void runTest(const char* name, const std::vector<int>& nums, int k, int expected) {
    int result = findKthLargest(nums, k);
    std::cout << name << " | Input = "; printVec(nums);
    std::cout << ", K = " << k << " | Output = " << result
              << " | Expected = " << expected << "\n";
    assert(result == expected);
}

int main() {
    // Test 1: Truong hop co ban
    runTest("Test 1", {7, 4, 6, 3, 9, 1}, 2, 7);

    // Test 2: Truong hop bien K = 1 (lon nhat), K = N (nho nhat), mang 1 phan tu
    runTest("Test 2a (K = 1)", {3, 2, 1, 5, 6, 4}, 1, 6);
    runTest("Test 2b (K = N)", {3, 2, 1, 5, 6, 4}, 6, 1);
    runTest("Test 2c (single)", {42}, 1, 42);

    // Test 3: Mang co gia tri trung lap va so am
    runTest("Test 3a (duplicates)", {3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4);
    runTest("Test 3b (negatives)", {-10, -3, -7, -1, -5}, 3, -5);

    std::cout << "All tests passed!\n";
    return 0;
}
