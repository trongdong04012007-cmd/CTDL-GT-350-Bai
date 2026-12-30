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

// Tim kiem phan tu trong mang da sap xep xoay vong (cac phan tu phan biet)
int searchCircularArray(const std::vector<int>& arr, int target) {
    int low = 0;
    int high = (int)arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        }

        // Kiem tra xem nua trai [low, mid] co tang dan khong
        if (arr[low] <= arr[mid]) {
            if (target >= arr[low] && target < arr[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            // Neu nua trai khong tang dan thi nua phai [mid, high] chac chan tang dan
            if (target > arr[mid] && target <= arr[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int out = searchCircularArray(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: " << out << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(out == expected);
}

int main() {
    // Test 1: Phan tu nam o nua phai da sap xep
    std::vector<int> a1 = {9, 10, 2, 5, 6, 8};
    runTest(1, a1, 5, 3);

    // Test 2: Phan tu nam o nua trai da sap xep
    runTest(2, a1, 10, 1);

    // Test 3: Mang co so am va khong tim thay phan tu
    std::vector<int> a3 = {4, 8, 12, -10, -5, 0, 2};
    runTest(3, a3, -5, 4);
    runTest(4, a3, 7, -1);

    // Test 5: Mang rong va mang 1 phan tu
    std::vector<int> a5 = {};
    runTest(5, a5, 3, -1);

    std::vector<int> a6 = {7};
    runTest(6, a6, 7, 0);
    runTest(7, a6, 1, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
