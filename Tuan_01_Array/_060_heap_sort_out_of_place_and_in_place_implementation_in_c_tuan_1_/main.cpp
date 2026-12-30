#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// ============================================================
// PHAN 1: OUT-OF-PLACE HEAP SORT (dung Min-Heap phu tro)
// ============================================================
class MinHeap {
private:
    std::vector<int> data_;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (data_[index] < data_[parent]) {
                std::swap(data_[index], data_[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        int n = static_cast<int>(data_.size());
        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < n && data_[left] < data_[smallest]) {
                smallest = left;
            }
            if (right < n && data_[right] < data_[smallest]) {
                smallest = right;
            }
            if (smallest == index) {
                break;
            }
            std::swap(data_[index], data_[smallest]);
            index = smallest;
        }
    }

public:
    explicit MinHeap(const std::vector<int>& arr) : data_(arr) {
        int n = static_cast<int>(data_.size());
        for (int i = n / 2 - 1; i >= 0; --i) {
            heapifyDown(i);
        }
    }

    bool empty() const {
        return data_.empty();
    }

    int popMin() {
        int minVal = data_[0];
        data_[0] = data_.back();
        data_.pop_back();
        if (!data_.empty()) {
            heapifyDown(0);
        }
        return minVal;
    }

    void push(int val) {
        data_.push_back(val);
        heapifyUp(static_cast<int>(data_.size()) - 1);
    }
};

// Out-of-place Heap Sort: tao mang ket qua moi tu Min-Heap
std::vector<int> heapSortOutOfPlace(const std::vector<int>& arr) {
    MinHeap minHeap(arr);
    std::vector<int> result;
    result.reserve(arr.size());
    while (!minHeap.empty()) {
        result.push_back(minHeap.popMin());
    }
    return result;
}

// ============================================================
// PHAN 2: IN-PLACE HEAP SORT (dung Max-Heap truc tiep tren mang)
// ============================================================
void maxHeapifyDown(std::vector<int>& arr, int heapSize, int index) {
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < heapSize && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < heapSize && arr[right] > arr[largest]) {
            largest = right;
        }
        if (largest == index) {
            break;
        }
        std::swap(arr[index], arr[largest]);
        index = largest;
    }
}

void heapSortInPlace(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return;
    }

    // Buoc 1: Xay dung Max-Heap tu duoi len (O(n))
    for (int i = n / 2 - 1; i >= 0; --i) {
        maxHeapifyDown(arr, n, i);
    }

    // Buoc 2: Lan luot dua phan tu lon nhat ve cuoi mang va thu nho heap
    for (int i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        maxHeapifyDown(arr, i, 0);
    }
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
    // Test 1: Mang co ban chua cac so duong va am
    {
        std::vector<int> input = {6, 4, 7, 1, 9, -2};
        std::vector<int> expected = {-2, 1, 4, 6, 7, 9};

        std::vector<int> outOfPlaceRes = heapSortOutOfPlace(input);
        std::vector<int> inPlaceRes = input;
        heapSortInPlace(inPlaceRes);

        std::cout << "Test 1:\n";
        std::cout << "  Input: ";
        printVector(input);
        std::cout << "\n  Output (Out-of-place): ";
        printVector(outOfPlaceRes);
        std::cout << "\n  Output (In-place):     ";
        printVector(inPlaceRes);
        std::cout << "\n  Expected:              ";
        printVector(expected);
        std::cout << "\n\n";

        assert(outOfPlaceRes == expected);
        assert(inPlaceRes == expected);
    }

    // Test 2: Mang co phan tu trung lap va sap xep nguoc
    {
        std::vector<int> input = {9, 5, 5, 3, 1, 1, -4, -4};
        std::vector<int> expected = {-4, -4, 1, 1, 3, 5, 5, 9};

        std::vector<int> outOfPlaceRes = heapSortOutOfPlace(input);
        std::vector<int> inPlaceRes = input;
        heapSortInPlace(inPlaceRes);

        std::cout << "Test 2:\n";
        std::cout << "  Input: ";
        printVector(input);
        std::cout << "\n  Output (Out-of-place): ";
        printVector(outOfPlaceRes);
        std::cout << "\n  Output (In-place):     ";
        printVector(inPlaceRes);
        std::cout << "\n  Expected:              ";
        printVector(expected);
        std::cout << "\n\n";

        assert(outOfPlaceRes == expected);
        assert(inPlaceRes == expected);
    }

    // Test 3: Truong hop bien (mang rong, 1 phan tu, da sap xep)
    {
        std::vector<int> emptyArr;
        std::vector<int> singleArr = {42};
        std::vector<int> sortedArr = {1, 2, 3, 4, 5};

        std::vector<int> outEmpty = heapSortOutOfPlace(emptyArr);
        std::vector<int> inEmpty = emptyArr;
        heapSortInPlace(inEmpty);

        std::vector<int> outSingle = heapSortOutOfPlace(singleArr);
        std::vector<int> inSingle = singleArr;
        heapSortInPlace(inSingle);

        std::vector<int> outSorted = heapSortOutOfPlace(sortedArr);
        std::vector<int> inSorted = sortedArr;
        heapSortInPlace(inSorted);

        std::cout << "Test 3:\n";
        std::cout << "  Input: [], [42], [1, 2, 3, 4, 5]\n";
        std::cout << "  Output (Out-of-place): ";
        printVector(outEmpty);
        std::cout << ", ";
        printVector(outSingle);
        std::cout << ", ";
        printVector(outSorted);
        std::cout << "\n  Expected: [], [42], [1, 2, 3, 4, 5]\n\n";

        assert(outEmpty.empty() && inEmpty.empty());
        assert(outSingle == singleArr && inSingle == singleArr);
        assert(outSorted == sortedArr && inSorted == sortedArr);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
