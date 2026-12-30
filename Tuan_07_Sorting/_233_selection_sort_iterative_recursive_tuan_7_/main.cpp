#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Sap xep chon theo cach lap (Iterative Selection Sort)
void selectionSortIterative(std::vector<int>& arr) {
    int n = (int)arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        // Tim chi so cua phan tu nho nhat trong doan [i + 1, n - 1]
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(arr[i], arr[minIdx]);
        }
    }
}

// Sap xep chon theo cach de quy (Recursive Selection Sort) bat dau tu chi so start
void selectionSortRecursive(std::vector<int>& arr, int start, int n) {
    if (start >= n - 1) {
        return;
    }
    int minIdx = start;
    // Tim phan tu nho nhat trong doan chua sap xep [start, n - 1]
    for (int j = start + 1; j < n; ++j) {
        if (arr[j] < arr[minIdx]) {
            minIdx = j;
        }
    }
    if (minIdx != start) {
        std::swap(arr[start], arr[minIdx]);
    }
    // Tiep tuc de quy cho phan mang con lai
    selectionSortRecursive(arr, start + 1, n);
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> outIter = input;
    std::vector<int> outRec = input;

    selectionSortIterative(outIter);
    selectionSortRecursive(outRec, 0, (int)outRec.size());

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output (Iterative): ";
    printVector(outIter);
    std::cout << "\n  Output (Recursive): ";
    printVector(outRec);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(outIter == expected);
    assert(outRec == expected);
}

int main() {
    runTest(1, {3, 5, 8, 4, 1, 9, -2}, {-2, 1, 3, 4, 5, 8, 9});
    runTest(2, {}, {});
    runTest(3, {7}, {7});
    runTest(4, {-5, -5, 0, 2, 2, 10}, {-5, -5, 0, 2, 2, 10});

    std::cout << "All tests passed!\n";
    return 0;
}
