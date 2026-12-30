#include <iostream>
#include <vector>
#include <cassert>

// Tron hai mang con da sap xep [left..mid] va [mid+1..right]
void mergeArrays(std::vector<int>& arr, std::vector<int>& temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int idx = left; idx <= right; ++idx) {
        arr[idx] = temp[idx];
    }
}

// Ham de quy Merge Sort (Top-down Divide & Conquer)
void mergeSortRec(std::vector<int>& arr, std::vector<int>& temp, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRec(arr, temp, left, mid);
    mergeSortRec(arr, temp, mid + 1, right);

    // Neu phan tu cuoi nua trai <= phan tu dau nua phai thi doan da co thu tu san
    if (arr[mid] <= arr[mid + 1]) {
        return;
    }

    mergeArrays(arr, temp, left, mid, right);
}

void mergeSort(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    std::vector<int> temp(arr.size());
    mergeSortRec(arr, temp, 0, static_cast<int>(arr.size()) - 1);
}

void printArray(const std::vector<int>& arr) {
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
    // Test 1: Mang hon hop co so am, so 0 va so duong
    {
        std::vector<int> input = {12, 3, 18, 24, 0, 5, -2, 11};
        std::vector<int> arr = input;
        std::vector<int> expected = {-2, 0, 3, 5, 11, 12, 18, 24};
        mergeSort(arr);
        std::cout << "Test 1 - Input: ";
        printArray(input);
        std::cout << " | Output: ";
        printArray(arr);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";
        assert(arr == expected);
    }

    // Test 2: Truong hop bien (mang rong va mang 1 phan tu)
    {
        std::vector<int> emptyArr;
        mergeSort(emptyArr);
        std::cout << "Test 2a - Input: [] | Output: ";
        printArray(emptyArr);
        std::cout << " | Expected: []\n";
        assert(emptyArr.empty());

        std::vector<int> singleArr = {99};
        std::vector<int> expectedSingle = {99};
        mergeSort(singleArr);
        std::cout << "Test 2b - Input: [99] | Output: ";
        printArray(singleArr);
        std::cout << " | Expected: [99]\n";
        assert(singleArr == expectedSingle);
    }

    // Test 3: Mang sap xep nguoc va co nhieu phan tu trung lap
    {
        std::vector<int> input = {10, 10, 5, 3, 3, 0, -4, -4, -10};
        std::vector<int> arr = input;
        std::vector<int> expected = {-10, -4, -4, 0, 3, 3, 5, 10, 10};
        mergeSort(arr);
        std::cout << "Test 3 - Input: ";
        printArray(input);
        std::cout << " | Output: ";
        printArray(arr);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";
        assert(arr == expected);
    }

    // Test 4: Mang da sap xep san
    {
        std::vector<int> input = {1, 2, 3, 4, 5};
        std::vector<int> arr = input;
        std::vector<int> expected = {1, 2, 3, 4, 5};
        mergeSort(arr);
        std::cout << "Test 4 - Input: ";
        printArray(input);
        std::cout << " | Output: ";
        printArray(arr);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";
        assert(arr == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
