#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Phan hoach Lomuto voi chon chot la trung vi cua 3 phan tu (median-of-three)
// giup tranh truong hop suy bien O(n^2) tren mang da sap xep hoac sap xep nguoc
int medianOfThreeIndex(std::vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;
    if (arr[mid] < arr[low]) {
        std::swap(arr[low], arr[mid]);
    }
    if (arr[high] < arr[low]) {
        std::swap(arr[low], arr[high]);
    }
    if (arr[mid] < arr[high]) {
        std::swap(arr[mid], arr[high]);
    }
    // Sau 3 phep so sanh, gia tri trung vi nam tai arr[high]
    return high;
}

int lomutoPartition(std::vector<int>& arr, int low, int high) {
    medianOfThreeIndex(arr, low, high);
    int pivot = arr[high];
    int pIndex = low;

    for (int i = low; i < high; ++i) {
        if (arr[i] <= pivot) {
            std::swap(arr[i], arr[pIndex]);
            ++pIndex;
        }
    }
    std::swap(arr[pIndex], arr[high]);
    return pIndex;
}

void quickSortRecursive(std::vector<int>& arr, int low, int high) {
    // Ap dung khu de quy duoi (tail-call elimination) tren ngan xep nho hon
    // de dam bao chieu sau stack toi da la O(log n)
    while (low < high) {
        int pivotIndex = lomutoPartition(arr, low, high);

        if (pivotIndex - low < high - pivotIndex) {
            quickSortRecursive(arr, low, pivotIndex - 1);
            low = pivotIndex + 1;
        } else {
            quickSortRecursive(arr, pivotIndex + 1, high);
            high = pivotIndex - 1;
        }
    }
}

void quickSort(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    quickSortRecursive(arr, 0, static_cast<int>(arr.size()) - 1);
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

int main() {
    // Test 1: Mang co ban voi so duong va am
    {
        std::vector<int> input = {9, -3, 5, 2, 6, 8, -6, 1, 3};
        std::vector<int> expected = {-6, -3, 1, 2, 3, 5, 6, 8, 9};
        std::vector<int> arr = input;

        quickSort(arr);

        std::cout << "Test 1:\n";
        std::cout << "  Input:    ";
        printVector(input);
        std::cout << "\n  Output:   ";
        printVector(arr);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 2: Mang co nhieu phan tu trung lap va sap xep giam dan
    {
        std::vector<int> input = {5, 5, 4, 3, 3, 3, 1, 0, -1, -1};
        std::vector<int> expected = {-1, -1, 0, 1, 3, 3, 3, 4, 5, 5};
        std::vector<int> arr = input;

        quickSort(arr);

        std::cout << "Test 2:\n";
        std::cout << "  Input:    ";
        printVector(input);
        std::cout << "\n  Output:   ";
        printVector(arr);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 3: Truong hop bien (mang rong, 1 phan tu, toan gia tri bang nhau, da sap xep)
    {
        std::vector<int> emptyArr;
        std::vector<int> singleArr = {99};
        std::vector<int> equalArr = {7, 7, 7, 7, 7};
        std::vector<int> sortedArr = {1, 2, 3, 4, 5};

        quickSort(emptyArr);
        quickSort(singleArr);
        quickSort(equalArr);
        quickSort(sortedArr);

        std::vector<int> expSingle = {99};
        std::vector<int> expEqual = {7, 7, 7, 7, 7};
        std::vector<int> expSorted = {1, 2, 3, 4, 5};

        std::cout << "Test 3:\n";
        std::cout << "  Input:    [], [99], [7, 7, 7, 7, 7], [1, 2, 3, 4, 5]\n";
        std::cout << "  Output:   ";
        printVector(emptyArr);
        std::cout << ", ";
        printVector(singleArr);
        std::cout << ", ";
        printVector(equalArr);
        std::cout << ", ";
        printVector(sortedArr);
        std::cout << "\n  Expected: [], [99], [7, 7, 7, 7, 7], [1, 2, 3, 4, 5]\n\n";

        assert(emptyArr.empty());
        assert(singleArr == expSingle);
        assert(equalArr == expEqual);
        assert(sortedArr == expSorted);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
