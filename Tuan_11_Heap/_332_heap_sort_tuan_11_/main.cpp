#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Vun dong (siftDown) tai nut idx cho Max-Heap co kich thuoc n (cai dat lap de dat O(1) bo nho)
static void siftDown(std::vector<int>& arr, size_t n, size_t idx) {
    while (true) {
        size_t largest = idx;
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;

        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }
        if (largest == idx) {
            break;
        }

        std::swap(arr[idx], arr[largest]);
        idx = largest;
    }
}

// Thuat toan Heap Sort sap xep mang tang dan tai cho (in-place)
void heapSort(std::vector<int>& arr) {
    size_t n = arr.size();
    if (n <= 1) {
        return;
    }

    // Buoc 1: Xay dung Max-Heap tu duoi len
    for (size_t i = n / 2; i > 0; --i) {
        siftDown(arr, n, i - 1);
    }

    // Buoc 2: Lan luot dua phan tu lon nhat ve cuoi mang va thu nho kich thuoc Heap
    for (size_t end = n - 1; end > 0; --end) {
        std::swap(arr[0], arr[end]);
        siftDown(arr, end, 0);
    }
}

static void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang hon hop co so am
    {
        std::vector<int> arr{6, 4, 7, 1, 9, -2};
        std::vector<int> input = arr;
        std::vector<int> expected{-2, 1, 4, 6, 7, 9};

        heapSort(arr);

        std::cout << "Test 1\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(arr == expected);
    }

    // Test 2: Mang giam dan va co nhieu phan tu trung lap
    {
        std::vector<int> arr{5, 2, 5, 1, 2, 9, 0, -4, -4};
        std::vector<int> input = arr;
        std::vector<int> expected{-4, -4, 0, 1, 2, 2, 5, 5, 9};

        heapSort(arr);

        std::cout << "Test 2\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(arr == expected);
    }

    // Test 3: Truong hop bien (mang da sap xep, 1 phan tu, va mang rong)
    {
        std::vector<int> arr{1, 2, 3, 4, 5};
        std::vector<int> input = arr;
        std::vector<int> expected{1, 2, 3, 4, 5};

        heapSort(arr);

        std::cout << "Test 3\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(arr == expected);

        std::vector<int> single{42};
        heapSort(single);
        assert(single == std::vector<int>{42});

        std::vector<int> emptyArr;
        heapSort(emptyArr);
        assert(emptyArr.empty());
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
