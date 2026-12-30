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

// Tim kiem nhi phan (chia doi khoang tim kiem) va dem so phep so sanh
int binarySearch(const std::vector<int>& arr, int target, int& comparisons) {
    comparisons = 0;
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        ++comparisons;
        if (arr[mid] == target) {
            return mid;
        }

        ++comparisons;
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

// Tim kiem tam phan (chia ba khoang tim kiem) va dem so phep so sanh
int ternarySearch(const std::vector<int>& arr, int target, int& comparisons) {
    comparisons = 0;
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        int third = (right - left) / 3;
        int mid1 = left + third;
        int mid2 = right - third;

        ++comparisons;
        if (arr[mid1] == target) {
            return mid1;
        }

        ++comparisons;
        if (arr[mid2] == target) {
            return mid2;
        }

        ++comparisons;
        if (target < arr[mid1]) {
            right = mid1 - 1;
        } else {
            ++comparisons;
            if (target > arr[mid2]) {
                left = mid2 + 1;
            } else {
                left = mid1 + 1;
                right = mid2 - 1;
            }
        }
    }
    return -1;
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int cmpBin = 0;
    int cmpTer = 0;
    int outBin = binarySearch(arr, target, cmpBin);
    int outTer = ternarySearch(arr, target, cmpTer);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output Binary: " << outBin << " (comparisons: " << cmpBin << "), "
              << "Ternary: " << outTer << " (comparisons: " << cmpTer << ")\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(outBin == expected);
    assert(outTer == expected);
}

int main() {
    // Test 1: Mang tang dan co nhieu phan tu, tim thay o nua phai
    std::vector<int> a1 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    runTest(1, a1, 8, 7);

    // Test 2: Mang co so am, khong tim thay phan tu
    std::vector<int> a2 = {-20, -10, -5, 0, 5, 10, 20};
    runTest(2, a2, 7, -1);

    // Test 3: Mang rong
    std::vector<int> a3 = {};
    runTest(3, a3, 3, -1);

    // Test 4: Mang 1 phan tu (tim thay va khong tim thay)
    std::vector<int> a4 = {99};
    runTest(4, a4, 99, 0);
    runTest(5, a4, 100, -1);

    // Test 6: Mang lon hon de so sanh so phep so sanh giua Binary va Ternary
    std::vector<int> a6;
    for (int i = 0; i < 27; ++i) {
        a6.push_back(i * 2);
    }
    runTest(6, a6, 52, 26);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
