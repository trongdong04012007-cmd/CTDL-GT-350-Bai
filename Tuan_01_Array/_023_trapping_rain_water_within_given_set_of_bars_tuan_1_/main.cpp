#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tinh tong luong nuoc mua dong lai giua cac cot (Two Pointers: O(n) thoi gian, O(1) bo nho)
long long trapRainWater(const std::vector<int>& heights) {
    int n = static_cast<int>(heights.size());
    if (n < 3) {
        return 0;
    }

    int left = 0;
    int right = n - 1;
    int leftMax = 0;
    int rightMax = 0;
    long long water = 0;

    // Hai con tro di chuyen tu hai dau vao giua, luon xu ly ben co chieu cao thap hon
    while (left < right) {
        if (heights[left] <= heights[right]) {
            if (heights[left] >= leftMax) {
                leftMax = heights[left];
            } else {
                water += static_cast<long long>(leftMax - heights[left]);
            }
            ++left;
        } else {
            if (heights[right] >= rightMax) {
                rightMax = heights[right];
            } else {
                water += static_cast<long long>(rightMax - heights[right]);
            }
            --right;
        }
    }

    return water;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& heights, long long expected) {
    long long output = trapRainWater(heights);
    std::cout << "Test " << testId << " | Input: ";
    printArray(heights);
    std::cout << " | Output: " << output << " | Expected: " << expected << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban nhieu ho nuoc
    runTest(1, {7, 0, 4, 2, 5, 0, 6, 4, 0, 5}, 25);

    // Test 2: Truong hop chuan voi nhieu dinh va thung lung
    runTest(2, {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6);

    // Test 3: Truong hop bien (mang rong, 1 phan tu, 2 phan tu, don dieu tang)
    runTest(3, {}, 0);
    runTest(4, {5}, 0);
    runTest(5, {1, 2, 3, 4, 5}, 0);

    // Test 4 (so thu tu 6): Truong hop co gia tri bang nhau va hai thanh bien cao
    runTest(6, {4, 2, 0, 3, 2, 5}, 9);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
