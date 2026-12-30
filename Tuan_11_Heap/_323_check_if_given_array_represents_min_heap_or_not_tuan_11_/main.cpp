#include <cassert>
#include <iostream>
#include <vector>

// Kiem tra mang 0-indexed co bieu dien mot Min-Heap hop le hay khong.
// Moi nut cha i (0 <= i <= (n - 2) / 2) phai nho hon hoac bang cac nut con cua no.
bool isMinHeap(const std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return true;
    }

    for (int i = 0; i <= (n - 2) / 2; ++i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[i] > arr[left]) {
            return false;
        }
        if (right < n && arr[i] > arr[right]) {
            return false;
        }
    }
    return true;
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void runTest(const char* name, const std::vector<int>& arr, bool expected) {
    bool result = isMinHeap(arr);
    std::cout << name << " | Input = ";
    printVec(arr);
    std::cout << " | Output = " << (result ? "true" : "false")
              << " | Expected = " << (expected ? "true" : "false") << "\n";
    assert(result == expected);
}

int main() {
    // Test 1: Mang la Min-Heap hop le
    runTest("Test 1a (valid min-heap)", {1, 3, 2, 7, 6, 4, 5}, true);
    runTest("Test 1b (valid min-heap)", {10, 15, 14, 25, 30}, true);

    // Test 2: Mang vi pham tinh chat Min-Heap (o goc hoac o nut la sau cung)
    runTest("Test 2a (invalid root)", {90, 15, 10, 7, 12, 2}, false);
    runTest("Test 2b (invalid right child)", {1, 3, 2, 7, 6, 4, 0}, false);

    // Test 3: Truong hop bien - rong, 1 phan tu, 2 phan tu, so am va trung lap
    runTest("Test 3a (empty)", {}, true);
    runTest("Test 3b (single)", {5}, true);
    runTest("Test 3c (two elements invalid)", {5, 3}, false);
    runTest("Test 3d (negatives & duplicates)", {-5, -5, -2, 0, -1}, true);

    std::cout << "All tests passed!\n";
    return 0;
}
