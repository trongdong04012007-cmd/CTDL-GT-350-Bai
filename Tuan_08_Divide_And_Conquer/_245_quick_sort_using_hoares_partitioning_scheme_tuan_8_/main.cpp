#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Phan hoach Hoare: chon pivot o giua de dam bao low <= j < high khi low < high
int hoarePartition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[low + (high - low) / 2];
    int i = low - 1;
    int j = high + 1;

    while (true) {
        do {
            ++i;
        } while (arr[i] < pivot);

        do {
            --j;
        } while (arr[j] > pivot);

        if (i >= j) {
            return j;
        }

        std::swap(arr[i], arr[j]);
    }
}

void quickSortHoareRange(std::vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }

    int p = hoarePartition(arr, low, high);
    // Luu y: voi Hoare, pivot khong nhat thiet nam tai p nen phai de quy [low .. p]
    quickSortHoareRange(arr, low, p);
    quickSortHoareRange(arr, p + 1, high);
}

void quickSortHoare(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    quickSortHoareRange(arr, 0, (int)arr.size() - 1);
}

std::string formatArray(const std::vector<int>& arr) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << arr[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Mang hon hop gom so am, duong va phan tu trung lap
    int raw1[] = {9, -3, 5, 2, 6, 8, -6, 1, 3, 5};
    std::vector<int> arr1(raw1, raw1 + sizeof(raw1) / sizeof(raw1[0]));
    std::vector<int> exp1 = arr1;
    std::sort(exp1.begin(), exp1.end());
    std::string in1Str = formatArray(arr1);
    quickSortHoare(arr1);
    std::cout << "Test 1 | Input: " << in1Str
              << " | Output: " << formatArray(arr1)
              << " | Expected: " << formatArray(exp1) << std::endl;
    assert(arr1 == exp1);

    // Test 2: Mang da sap xep va mang sap xep nguoc
    int raw2a[] = {1, 2, 3, 4, 5};
    std::vector<int> arr2a(raw2a, raw2a + sizeof(raw2a) / sizeof(raw2a[0]));
    std::vector<int> exp2a = arr2a;
    quickSortHoare(arr2a);
    std::cout << "Test 2a | Input: [1, 2, 3, 4, 5] | Output: " << formatArray(arr2a)
              << " | Expected: " << formatArray(exp2a) << std::endl;
    assert(arr2a == exp2a);

    int raw2b[] = {5, 4, 3, 2, 1};
    std::vector<int> arr2b(raw2b, raw2b + sizeof(raw2b) / sizeof(raw2b[0]));
    std::vector<int> exp2b = exp2a;
    quickSortHoare(arr2b);
    std::cout << "Test 2b | Input: [5, 4, 3, 2, 1] | Output: " << formatArray(arr2b)
              << " | Expected: " << formatArray(exp2b) << std::endl;
    assert(arr2b == exp2b);

    // Test 3: Truong hop bien - rong, 1 phan tu, toan gia tri bang nhau
    std::vector<int> arr3a;
    quickSortHoare(arr3a);
    std::cout << "Test 3a | Input: [] | Output: " << formatArray(arr3a)
              << " | Expected: []" << std::endl;
    assert(arr3a.empty());

    std::vector<int> arr3b(1, 7);
    quickSortHoare(arr3b);
    std::cout << "Test 3b | Input: [7] | Output: " << formatArray(arr3b)
              << " | Expected: [7]" << std::endl;
    assert(arr3b.size() == 1 && arr3b[0] == 7);

    std::vector<int> arr3c(4, 2);
    std::vector<int> exp3c(4, 2);
    quickSortHoare(arr3c);
    std::cout << "Test 3c | Input: [2, 2, 2, 2] | Output: " << formatArray(arr3c)
              << " | Expected: " << formatArray(exp3c) << std::endl;
    assert(arr3c == exp3c);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
