#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

// Thuat toan Quickselect tim phan tu nho thu k (k bat dau tu 1)
// Ket hop chon pivot ngau nhien va phan hoach 3 duong (Dutch National Flag)
// de dat do phuc tap trung binh O(n) ke ca khi co nhieu phan tu trung lap
int quickSelect(std::vector<int> arr, int k, std::mt19937& rng) {
    int n = static_cast<int>(arr.size());
    if (k < 1 || k > n) {
        throw std::out_of_range("k out of range");
    }

    int targetIdx = k - 1;
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        if (left == right) {
            return arr[left];
        }

        // Chon pivot ngau nhien trong doan [left, right]
        std::uniform_int_distribution<int> dist(left, right);
        int pivotVal = arr[dist(rng)];

        // Phan hoach 3 duong:
        // [left .. lt - 1] < pivotVal
        // [lt .. gt] == pivotVal
        // [gt + 1 .. right] > pivotVal
        int lt = left;
        int i = left;
        int gt = right;
        while (i <= gt) {
            if (arr[i] < pivotVal) {
                std::swap(arr[lt], arr[i]);
                ++lt;
                ++i;
            } else if (arr[i] > pivotVal) {
                std::swap(arr[i], arr[gt]);
                --gt;
            } else {
                ++i;
            }
        }

        if (targetIdx < lt) {
            right = lt - 1;
        } else if (targetIdx > gt) {
            left = gt + 1;
        } else {
            return arr[targetIdx];
        }
    }

    return arr[targetIdx];
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    std::mt19937 rng(42);

    // Test 1: Mang co ban tim phan tu nho thu k
    {
        std::vector<int> arr = {7, 4, 6, 3, 9, 1};
        int k = 2;
        int expected = 3;
        int output = quickSelect(arr, k, rng);

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: " << output << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(output == expected);
    }

    // Test 2: Mang co 1 phan tu (truong hop bien)
    {
        std::vector<int> arr = {99};
        int k = 1;
        int expected = 99;
        int output = quickSelect(arr, k, rng);

        std::cout << "Test 2:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: " << output << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(output == expected);
    }

    // Test 3: Mang co so am, trung lap nhieu lan, va kiem tra bat bien voi tat ca k
    {
        std::vector<int> arr = {-5, 2, 2, -10, 7, 2, 0, -5, 12};
        std::vector<int> sortedArr = arr;
        std::sort(sortedArr.begin(), sortedArr.end());

        int k = 5;
        int expected = sortedArr[k - 1]; // Gia tri 2
        int output = quickSelect(arr, k, rng);

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: " << output << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(output == expected);

        // Kiem tra tinh dung dan cho moi k tu 1 den n
        for (int idx = 1; idx <= static_cast<int>(arr.size()); ++idx) {
            assert(quickSelect(arr, idx, rng) == sortedArr[idx - 1]);
        }
    }

    std::cout << "All tests passed!\n";
    return 0;
}
