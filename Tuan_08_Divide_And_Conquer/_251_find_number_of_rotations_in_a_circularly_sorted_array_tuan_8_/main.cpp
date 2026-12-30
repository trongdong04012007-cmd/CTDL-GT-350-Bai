#include <cassert>
#include <iostream>
#include <vector>

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (int i = 0; i < (int)arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < (int)arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Tim so lan xoay (theo chieu kim dong ho / dich phai) cua mang da sap xep xoay vong (khong trung lap)
// So lan xoay chinh la chi so cua phan tu nho nhat trong mang
int findRotationCount(const std::vector<int>& arr) {
    int n = (int)arr.size();
    if (n == 0) {
        return 0;
    }

    int low = 0;
    int high = n - 1;

    while (low <= high) {
        // Neu doan [low, high] da tang dan thi arr[low] chinh la phan tu nho nhat
        if (arr[low] <= arr[high]) {
            return low;
        }

        int mid = low + (high - low) / 2;
        int next = (mid + 1) % n;
        int prev = (mid - 1 + n) % n;

        // Phan tu nho nhat la phan tu duy nhat nho hon ca hai phan tu ke no
        if (arr[mid] <= arr[next] && arr[mid] <= arr[prev]) {
            return mid;
        }

        // Neu nua phai [mid, high] da sap xep, diem xoay nam o ben trai
        if (arr[mid] <= arr[high]) {
            high = mid - 1;
        } else {
            // Nua trai [low, mid] da sap xep, diem xoay nam o ben phai
            low = mid + 1;
        }
    }
    return 0;
}

void runTest(int testId, const std::vector<int>& arr, int expected) {
    int out = findRotationCount(arr);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << "\n";
    std::cout << "Output: " << out << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(out == expected);
}

int main() {
    // Test 1: Xoay 3 lan
    std::vector<int> a1 = {8, 9, 10, 2, 5, 6};
    runTest(1, a1, 3);

    // Test 2: Mang khong xoay (0 lan)
    std::vector<int> a2 = {2, 5, 6, 8, 9, 10};
    runTest(2, a2, 0);

    // Test 3: Xoay n - 1 lan va mang co so am
    std::vector<int> a3 = {-1, 0, 4, 7, -10};
    runTest(3, a3, 4);

    // Test 4: Mang rong va mang 1 phan tu
    std::vector<int> a4 = {};
    runTest(4, a4, 0);

    std::vector<int> a5 = {12};
    runTest(5, a5, 0);

    // Test 6: Mang 2 phan tu da xoay
    std::vector<int> a6 = {10, 3};
    runTest(6, a6, 1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
