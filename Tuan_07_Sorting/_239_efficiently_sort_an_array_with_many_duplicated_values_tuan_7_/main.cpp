#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Phan hoach 3 nhanh (Dutch National Flag Partition) cho mang co nhieu gia tri trung lap:
// Sau khi phan hoach:
//   - arr[low .. lt - 1] < pivot
//   - arr[lt .. gt]      == pivot
//   - arr[gt + 1 .. high] > pivot
void threeWayPartition(std::vector<int>& arr, int low, int high, int& lt, int& gt) {
    // Chon phan tu giua lam chot de tranh truong hop xau nhat tren mang da co thu tu
    int mid = low + (high - low) / 2;
    std::swap(arr[low], arr[mid]);
    int pivot = arr[low];

    lt = low;
    gt = high;
    int i = low + 1;

    while (i <= gt) {
        if (arr[i] < pivot) {
            std::swap(arr[lt], arr[i]);
            ++lt;
            ++i;
        } else if (arr[i] > pivot) {
            std::swap(arr[i], arr[gt]);
            --gt;
        } else {
            ++i;
        }
    }
}

// Thuat toan 3-Way Quicksort toi uu cho mang chua nhieu gia tri trung lap
void quickSort3Way(std::vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }
    int lt = low;
    int gt = high;
    threeWayPartition(arr, low, high, lt, gt);

    // Bo qua toan bo doan [lt .. gt] vi tat ca deu bang pivot
    quickSort3Way(arr, low, lt - 1);
    quickSort3Way(arr, gt + 1, high);
}

void sortArrayWithManyDuplicates(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    quickSort3Way(arr, 0, (int)arr.size() - 1);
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
    std::vector<int> output = input;
    sortArrayWithManyDuplicates(output);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
}

int main() {
    runTest(1, {4, 2, 40, 10, 10, 1, 4, 2, 1, 10, 40}, {1, 1, 2, 2, 4, 4, 10, 10, 10, 40, 40});
    runTest(2, {}, {});
    runTest(3, {7, 7, 7, 7, 7}, {7, 7, 7, 7, 7});
    runTest(4,
            {1000000, -500000, 0, 1000000, -500000, 0, 42, -500000},
            {-500000, -500000, -500000, 0, 0, 42, 1000000, 1000000});

    std::cout << "All tests passed!\n";
    return 0;
}
