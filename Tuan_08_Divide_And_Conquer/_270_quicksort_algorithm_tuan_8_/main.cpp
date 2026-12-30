#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Phan hoach Hoare voi chot (pivot) o giua doan [low..high]
// Dam bao chi so tra ve j thoa man low <= j < high khi low < high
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

// Ham de quy Quicksort theo mo hinh Chia de tri
void quickSortRec(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int p = hoarePartition(arr, low, high);
        quickSortRec(arr, low, p);
        quickSortRec(arr, p + 1, high);
    }
}

void quickSort(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    quickSortRec(arr, 0, static_cast<int>(arr.size()) - 1);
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
    // Test 1: Mang ngau nhien co ban
    {
        std::vector<int> input = {9, -3, 5, 2, 6, 8, -6, 1, 3};
        std::vector<int> arr = input;
        std::vector<int> expected = {-6, -3, 1, 2, 3, 5, 6, 8, 9};
        quickSort(arr);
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
        quickSort(emptyArr);
        std::cout << "Test 2a - Input: [] | Output: ";
        printArray(emptyArr);
        std::cout << " | Expected: []\n";
        assert(emptyArr.empty());

        std::vector<int> singleArr = {7};
        std::vector<int> expectedSingle = {7};
        quickSort(singleArr);
        std::cout << "Test 2b - Input: [7] | Output: ";
        printArray(singleArr);
        std::cout << " | Expected: [7]\n";
        assert(singleArr == expectedSingle);
    }

    // Test 3: Mang tat ca bang nhau va mang sap xep nguoc co trung lap
    {
        std::vector<int> equalArr = {4, 4, 4, 4, 4};
        std::vector<int> expectedEqual = {4, 4, 4, 4, 4};
        quickSort(equalArr);
        std::cout << "Test 3a - Input: [4, 4, 4, 4, 4] | Output: ";
        printArray(equalArr);
        std::cout << " | Expected: [4, 4, 4, 4, 4]\n";
        assert(equalArr == expectedEqual);

        std::vector<int> revInput = {10, 8, 8, 5, 0, -2, -2, -9};
        std::vector<int> revArr = revInput;
        std::vector<int> expectedRev = {-9, -2, -2, 0, 5, 8, 8, 10};
        quickSort(revArr);
        std::cout << "Test 3b - Input: ";
        printArray(revInput);
        std::cout << " | Output: ";
        printArray(revArr);
        std::cout << " | Expected: ";
        printArray(expectedRev);
        std::cout << "\n";
        assert(revArr == expectedRev);
    }

    // Test 4: Mang da sap xep san
    {
        std::vector<int> input = {-5, -1, 0, 2, 4, 7, 10};
        std::vector<int> arr = input;
        std::vector<int> expected = {-5, -1, 0, 2, 4, 7, 10};
        quickSort(arr);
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
