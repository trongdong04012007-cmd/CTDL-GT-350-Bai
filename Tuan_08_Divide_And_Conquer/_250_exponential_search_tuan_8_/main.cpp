#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (int i = 0; i < (int)arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < (int)arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Tim kiem nhi phan tren doan [left, right]
int binarySearchRange(const std::vector<int>& arr, int left, int right, int target) {
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        }
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

// Tim kiem luy thua (Exponential Search): tim khoang tang gap doi roi Binary Search
int exponentialSearch(const std::vector<int>& arr, int target) {
    int n = (int)arr.size();
    if (n == 0) {
        return -1;
    }

    // Kiem tra phan tu dau tien
    if (arr[0] == target) {
        return 0;
    }

    // Nhan doi chi so bound cho den khi vuot qua mang hoac arr[bound] >= target
    int bound = 1;
    while (bound < n && arr[bound] < target) {
        bound *= 2;
    }

    // Target chi co the nam trong doan [bound / 2, min(bound, n - 1)]
    return binarySearchRange(arr, bound / 2, std::min(bound, n - 1), target);
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int out = exponentialSearch(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: " << out << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(out == expected);
}

int main() {
    // Test 1: Phan tu nam gan cuoi mang
    std::vector<int> a1 = {2, 3, 4, 10, 40, 55, 70, 90};
    runTest(1, a1, 55, 5);

    // Test 2: Phan tu o vi tri dau tien (index 0)
    runTest(2, a1, 2, 0);

    // Test 3: Mang co so am, khong tim thay phan tu
    std::vector<int> a3 = {-15, -8, -1, 0, 5, 12, 30};
    runTest(3, a3, 6, -1);

    // Test 4: Mang rong va mang 1 phan tu
    std::vector<int> a4 = {};
    runTest(4, a4, 5, -1);

    std::vector<int> a5 = {100};
    runTest(5, a5, 100, 0);
    runTest(6, a5, 50, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
