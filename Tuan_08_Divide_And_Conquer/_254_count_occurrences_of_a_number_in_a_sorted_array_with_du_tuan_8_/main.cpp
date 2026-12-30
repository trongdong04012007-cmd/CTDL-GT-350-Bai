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

// Tim vi tri xuat hien dau tien (findFirst = true) hoac cuoi cung (findFirst = false)
int findOccurrence(const std::vector<int>& arr, int target, bool findFirst) {
    int low = 0;
    int high = (int)arr.size() - 1;
    int result = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            result = mid;
            if (findFirst) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return result;
}

// Dem so lan xuat hien cua target trong mang da sap xep bang Binary Search
int countOccurrences(const std::vector<int>& arr, int target) {
    int first = findOccurrence(arr, target, true);
    if (first == -1) {
        return 0;
    }
    int last = findOccurrence(arr, target, false);
    return last - first + 1;
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int out = countOccurrences(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: " << out << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(out == expected);
}

int main() {
    // Test 1: Phan tu xuat hien nhieu lan
    std::vector<int> a1 = {2, 5, 5, 5, 6, 6, 8, 9, 9, 9};
    runTest(1, a1, 5, 3);
    runTest(2, a1, 6, 2);

    // Test 3: Phan tu xuat hien 1 lan va khong xuat hien
    runTest(3, a1, 8, 1);
    runTest(4, a1, 7, 0);

    // Test 5: Mang co so am va tat ca phan tu giong nhau
    std::vector<int> a5 = {-3, -3, -3, -3, -3};
    runTest(5, a5, -3, 5);

    // Test 6: Mang rong va mang 1 phan tu
    std::vector<int> a6 = {};
    runTest(6, a6, 1, 0);

    std::vector<int> a7 = {42};
    runTest(7, a7, 42, 1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
