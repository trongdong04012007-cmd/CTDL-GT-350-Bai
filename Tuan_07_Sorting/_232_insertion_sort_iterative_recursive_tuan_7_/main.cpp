#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Sap xep chen theo cach lap (Iterative Insertion Sort)
void insertionSortIterative(std::vector<int>& arr) {
    int n = (int)arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        // Dich chuyen cac phan tu lon hon key sang phai 1 vi tri
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Sap xep chen theo cach de quy (Recursive Insertion Sort) cho n phan tu dau
void insertionSortRecursive(std::vector<int>& arr, int n) {
    if (n <= 1) {
        return;
    }
    // Sap xep truoc n - 1 phan tu dau tien
    insertionSortRecursive(arr, n - 1);

    // Chen phan tu thu n - 1 vao dung vi tri trong doan da sap xep
    int key = arr[n - 1];
    int j = n - 2;
    while (j >= 0 && arr[j] > key) {
        arr[j + 1] = arr[j];
        --j;
    }
    arr[j + 1] = key;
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

    insertionSortIterative(outIter);
    insertionSortRecursive(outRec, (int)outRec.size());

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
    runTest(1, {3, 8, 5, 4, 1, 9, -2}, {-2, 1, 3, 4, 5, 8, 9});
    runTest(2, {}, {});
    runTest(3, {42}, {42});
    runTest(4, {5, 5, 4, 3, 2, 1, 1}, {1, 1, 2, 3, 4, 5, 5});

    std::cout << "All tests passed!\n";
    return 0;
}
