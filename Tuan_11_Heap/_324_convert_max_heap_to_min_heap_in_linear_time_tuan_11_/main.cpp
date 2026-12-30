#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Day phan tu tai chi so i xuong duoi theo tinh chat Min-Heap (khong de quy, O(1) khong gian)
void minHeapify(std::vector<int>& arr, int n, int i) {
    while (true) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] < arr[smallest]) {
            smallest = left;
        }
        if (right < n && arr[right] < arr[smallest]) {
            smallest = right;
        }
        if (smallest == i) {
            break;
        }
        std::swap(arr[i], arr[smallest]);
        i = smallest;
    }
}

// Chuyen doi Max-Heap thanh Min-Heap tai cho trong thoi gian tuyen tinh O(N)
// bang cach heapify tu duoi len (bat dau tu nut cha cuoi cung).
void convertMaxToMinHeap(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = (n / 2) - 1; i >= 0; --i) {
        minHeapify(arr, n, i);
    }
}

bool isMinHeap(const std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) return true;
    for (int i = 0; i <= (n - 2) / 2; ++i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && arr[i] > arr[left]) return false;
        if (right < n && arr[i] > arr[right]) return false;
    }
    return true;
}

bool sameMultiset(std::vector<int> a, std::vector<int> b) {
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void runTest(const char* name, const std::vector<int>& maxHeapInput) {
    std::vector<int> arr = maxHeapInput;
    convertMaxToMinHeap(arr);
    bool valid = isMinHeap(arr);
    bool preserved = sameMultiset(maxHeapInput, arr);

    std::cout << name << " | Input = "; printVec(maxHeapInput);
    std::cout << " | Output = "; printVec(arr);
    std::cout << " | ValidMinHeap = " << (valid ? "true" : "false") << "\n";

    assert(valid);
    assert(preserved);
}

int main() {
    // Test 1: Max-Heap chuan co ca so am
    runTest("Test 1", {9, 4, 7, 1, -2, 6, 5});

    // Test 2: Truong hop bien - rong va 1 phan tu
    runTest("Test 2a (empty)", {});
    runTest("Test 2b (single)", {10});

    // Test 3: Max-Heap nhieu phan tu trung lap va toan so am
    runTest("Test 3a (duplicates)", {20, 18, 10, 12, 9, 9, 3, 5, 6, 8});
    runTest("Test 3b (all negatives)", {-1, -2, -3, -4, -5});

    std::cout << "All tests passed!\n";
    return 0;
}
