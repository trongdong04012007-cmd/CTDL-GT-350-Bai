#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Phan hoach 3 duong (Dutch National Flag):
// [low .. lt - 1] < pivot, [lt .. gt] == pivot, [gt + 1 .. high] > pivot
void partitionDutchNationalFlag(std::vector<int>& arr, int low, int high, int& lt, int& gt) {
    int mid = low + (high - low) / 2;
    std::swap(arr[low], arr[mid]);
    int pivot = arr[low];

    lt = low;
    int i = low + 1;
    gt = high;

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

void quickSortDNF(std::vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }

    int lt = 0;
    int gt = 0;
    partitionDutchNationalFlag(arr, low, high, lt, gt);

    // Bo qua toan bo doan [lt .. gt] da bang pivot
    quickSortDNF(arr, low, lt - 1);
    quickSortDNF(arr, gt + 1, high);
}

void sortWithDNF(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    quickSortDNF(arr, 0, (int)arr.size() - 1);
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
    // Test 1: Mang chua rat nhieu phan tu trung lap
    int raw1[] = {4, 9, 4, 4, 1, 9, 4, 4, 9, 4, 4, 1, 4};
    std::vector<int> arr1(raw1, raw1 + sizeof(raw1) / sizeof(raw1[0]));
    std::vector<int> exp1 = arr1;
    std::sort(exp1.begin(), exp1.end());
    std::string in1Str = formatArray(arr1);
    sortWithDNF(arr1);
    std::cout << "Test 1 | Input: " << in1Str
              << " | Output: " << formatArray(arr1)
              << " | Expected: " << formatArray(exp1) << std::endl;
    assert(arr1 == exp1);

    // Test 2: Mang hon hop so am, so 0 va so duong
    int raw2[] = {-5, 10, 0, -5, 3, 2, 10, -1, 0};
    std::vector<int> arr2(raw2, raw2 + sizeof(raw2) / sizeof(raw2[0]));
    std::vector<int> exp2 = arr2;
    std::sort(exp2.begin(), exp2.end());
    std::string in2Str = formatArray(arr2);
    sortWithDNF(arr2);
    std::cout << "Test 2 | Input: " << in2Str
              << " | Output: " << formatArray(arr2)
              << " | Expected: " << formatArray(exp2) << std::endl;
    assert(arr2 == exp2);

    // Test 3: Truong hop bien - rong, 1 phan tu, toan gia tri giong nhau
    std::vector<int> arr3a;
    sortWithDNF(arr3a);
    std::cout << "Test 3a | Input: [] | Output: " << formatArray(arr3a)
              << " | Expected: []" << std::endl;
    assert(arr3a.empty());

    std::vector<int> arr3b(1, 99);
    sortWithDNF(arr3b);
    std::cout << "Test 3b | Input: [99] | Output: " << formatArray(arr3b)
              << " | Expected: [99]" << std::endl;
    assert(arr3b.size() == 1 && arr3b[0] == 99);

    std::vector<int> arr3c(5, 5);
    std::vector<int> exp3c(5, 5);
    sortWithDNF(arr3c);
    std::cout << "Test 3c | Input: [5, 5, 5, 5, 5] | Output: " << formatArray(arr3c)
              << " | Expected: " << formatArray(exp3c) << std::endl;
    assert(arr3c == exp3c);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
