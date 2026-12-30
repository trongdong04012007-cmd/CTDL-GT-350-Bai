#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Sap xep noi bot theo cach lap (Iterative Bubble Sort) co toi uu dung som
void bubbleSortIterative(std::vector<int>& arr) {
    int n = (int)arr.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        // Day phan tu lon nhat trong doan chua sap xep ve cuoi
        for (int j = 0; j < n - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        // Neu khong co lan hoan doi nao thi mang da duoc sap xep
        if (!swapped) {
            break;
        }
    }
}

// Sap xep noi bot theo cach de quy (Recursive Bubble Sort) cho n phan tu dau
void bubbleSortRecursive(std::vector<int>& arr, int n) {
    if (n <= 1) {
        return;
    }
    bool swapped = false;
    // Mot luot duyet day phan tu lon nhat ve vi tri n - 1
    for (int i = 0; i < n - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            std::swap(arr[i], arr[i + 1]);
            swapped = true;
        }
    }
    // Dung som neu mang da co thu tu
    if (!swapped) {
        return;
    }
    // De quy cho n - 1 phan tu con lai
    bubbleSortRecursive(arr, n - 1);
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

    bubbleSortIterative(outIter);
    bubbleSortRecursive(outRec, (int)outRec.size());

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
    runTest(3, {100}, {100});
    runTest(4, {9, 4, 4, 0, -1, -3, -3}, {-3, -3, -1, 0, 4, 4, 9});

    std::cout << "All tests passed!\n";
    return 0;
}
