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

// Tim kiem noi suy tren mang da sap xep tang dan
int interpolationSearch(const std::vector<int>& arr, int target) {
    int low = 0;
    int high = (int)arr.size() - 1;

    while (low <= high && target >= arr[low] && target <= arr[high]) {
        // Xu ly truong hop tat ca phan tu trong doan [low, high] bang nhau (tranh chia cho 0)
        if (arr[low] == arr[high]) {
            if (arr[low] == target) {
                return low;
            }
            return -1;
        }

        // Uoc luong vi tri pos theo cong thuc noi suy tuyen tinh (dung long long tranh tran so)
        long long offset = (long long)(target - arr[low]) * (high - low) / (arr[high] - arr[low]);
        int pos = low + (int)offset;

        if (arr[pos] == target) {
            return pos;
        }
        if (arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    return -1;
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int out = interpolationSearch(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: " << out << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(out == expected);
}

int main() {
    // Test 1: Mang phan bo deu, tim thay gia tri
    std::vector<int> a1 = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    runTest(1, a1, 70, 6);

    // Test 2: Mang phan bo khong deu va co so am
    std::vector<int> a2 = {-50, -10, 0, 1, 2, 100, 500, 1000};
    runTest(2, a2, 100, 5);
    runTest(3, a2, 250, -1);

    // Test 4: Mang rong va mang 1 phan tu
    std::vector<int> a4 = {};
    runTest(4, a4, 10, -1);

    std::vector<int> a5 = {15};
    runTest(5, a5, 15, 0);
    runTest(6, a5, 20, -1);

    // Test 7: Mang gom cac phan tu trung nhau hoan toan (kiem tra chia cho 0)
    std::vector<int> a7 = {5, 5, 5, 5};
    runTest(7, a7, 5, 0);
    runTest(8, a7, 6, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
