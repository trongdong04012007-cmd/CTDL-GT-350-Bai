#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int INSERTION_SORT_THRESHOLD = 10;

// Sap xep chen cho doan mang con kich thuoc nho [low .. high]
void insertionSort(std::vector<int>& arr, int low, int high) {
    for (int i = low + 1; i <= high; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Phan hoach Lomuto ket hop chon pivot o giua de han che truong hop xau nhat
int partitionLomuto(std::vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;
    std::swap(arr[mid], arr[high]);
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

// Hybrid QuickSort: dung Insertion Sort khi doan nho va khu de quy duoi
void hybridQuickSortRange(std::vector<int>& arr, int low, int high) {
    while (low < high) {
        if (high - low + 1 < INSERTION_SORT_THRESHOLD) {
            insertionSort(arr, low, high);
            break;
        }

        int pivot = partitionLomuto(arr, low, high);

        // De quy tren nua nho hon truoc de giu do sau ngan xep O(log N)
        if (pivot - low < high - pivot) {
            hybridQuickSortRange(arr, low, pivot - 1);
            low = pivot + 1;
        } else {
            hybridQuickSortRange(arr, pivot + 1, high);
            high = pivot - 1;
        }
    }
}

void hybridQuickSort(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }
    hybridQuickSortRange(arr, 0, (int)arr.size() - 1);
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
    // Test 1: Mang lon hon nguong (>= 10) gom so am, duong va trung lap
    int raw1[] = {15, -3, 9, 0, 15, 7, 2, -8, 4, 11, 6, 1, 19, -1, 3, 8, 5, 12, 10, -5};
    std::vector<int> arr1(raw1, raw1 + sizeof(raw1) / sizeof(raw1[0]));
    std::vector<int> exp1 = arr1;
    std::sort(exp1.begin(), exp1.end());
    std::string in1Str = formatArray(arr1);
    hybridQuickSort(arr1);
    std::cout << "Test 1 | Input: " << in1Str
              << " | Output: " << formatArray(arr1)
              << " | Expected: " << formatArray(exp1) << std::endl;
    assert(arr1 == exp1);

    // Test 2: Mang nho hon nguong (< 10) chi dung nhanh Insertion Sort
    int raw2[] = {5, 2, 4, 1, 3};
    std::vector<int> arr2(raw2, raw2 + sizeof(raw2) / sizeof(raw2[0]));
    std::vector<int> exp2 = arr2;
    std::sort(exp2.begin(), exp2.end());
    std::string in2Str = formatArray(arr2);
    hybridQuickSort(arr2);
    std::cout << "Test 2 | Input: " << in2Str
              << " | Output: " << formatArray(arr2)
              << " | Expected: " << formatArray(exp2) << std::endl;
    assert(arr2 == exp2);

    // Test 3: Truong hop bien - mang rong, 1 phan tu, va mang giam dan
    std::vector<int> arr3a;
    hybridQuickSort(arr3a);
    std::cout << "Test 3a | Input: [] | Output: " << formatArray(arr3a)
              << " | Expected: []" << std::endl;
    assert(arr3a.empty());

    std::vector<int> arr3b(1, 42);
    hybridQuickSort(arr3b);
    std::cout << "Test 3b | Input: [42] | Output: " << formatArray(arr3b)
              << " | Expected: [42]" << std::endl;
    assert(arr3b.size() == 1 && arr3b[0] == 42);

    int raw3c[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    std::vector<int> arr3c(raw3c, raw3c + sizeof(raw3c) / sizeof(raw3c[0]));
    std::vector<int> exp3c = arr3c;
    std::sort(exp3c.begin(), exp3c.end());
    std::string in3cStr = formatArray(arr3c);
    hybridQuickSort(arr3c);
    std::cout << "Test 3c | Input: " << in3cStr
              << " | Output: " << formatArray(arr3c)
              << " | Expected: " << formatArray(exp3c) << std::endl;
    assert(arr3c == exp3c);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
