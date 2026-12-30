#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Ham tron hai doan da sap xep [left..mid] va [mid+1..right] dung mang tam temp
void mergeRange(std::vector<int>& arr, std::vector<int>& temp, int left, int mid, int right) {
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

// Merge Sort khong de quy (Bottom-up Merge Sort)
void iterativeMergeSort(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return;
    }

    std::vector<int> temp(arr.size());

    // Tang dan kich thuoc mang con m = 1, 2, 4, 8, ...
    for (int m = 1; m < n; m *= 2) {
        // Tron tung cap mang con ke nhau [left..mid] va [mid+1..right]
        for (int left = 0; left < n - m; left += 2 * m) {
            int mid = left + m - 1;
            int right = std::min(left + 2 * m - 1, n - 1);
            if (arr[mid] > arr[mid + 1]) {
                mergeRange(arr, temp, left, mid, right);
            }
        }
    }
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
    // Test 1: Mang co kich thuoc khong phai luy thua cua 2
    {
        std::vector<int> input = {12, 11, 13, 5, 6, 7};
        std::vector<int> arr = input;
        std::vector<int> expected = {5, 6, 7, 11, 12, 13};
        iterativeMergeSort(arr);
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
        iterativeMergeSort(emptyArr);
        std::cout << "Test 2a - Input: [] | Output: ";
        printArray(emptyArr);
        std::cout << " | Expected: []\n";
        assert(emptyArr.empty());

        std::vector<int> singleArr = {42};
        std::vector<int> expectedSingle = {42};
        iterativeMergeSort(singleArr);
        std::cout << "Test 2b - Input: [42] | Output: ";
        printArray(singleArr);
        std::cout << " | Expected: [42]\n";
        assert(singleArr == expectedSingle);
    }

    // Test 3: Mang dao nguoc co so am va gia tri trung lap
    {
        std::vector<int> input = {9, -3, 5, 9, -10, 0, 5, -3};
        std::vector<int> arr = input;
        std::vector<int> expected = {-10, -3, -3, 0, 5, 5, 9, 9};
        iterativeMergeSort(arr);
        std::cout << "Test 3 - Input: ";
        printArray(input);
        std::cout << " | Output: ";
        printArray(arr);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";
        assert(arr == expected);
    }

    // Test 4: Mang da sap xep san (kich thuoc luy thua cua 2)
    {
        std::vector<int> input = {1, 2, 3, 4, 5, 6, 7, 8};
        std::vector<int> arr = input;
        std::vector<int> expected = {1, 2, 3, 4, 5, 6, 7, 8};
        iterativeMergeSort(arr);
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
