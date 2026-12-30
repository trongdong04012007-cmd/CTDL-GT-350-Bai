#include <iostream>
#include <vector>
#include <cstdlib>
#include <climits>
#include <cassert>

// Dem so gia tri tuyet doi phan biet trong mang da sap xep bang hai con tro O(n) thoi gian, O(1) bo nho
int countDistinctAbsoluteValues(const std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n == 0) {
        return 0;
    }

    int left = 0;
    int right = n - 1;
    int count = 0;

    while (left <= right) {
        // Dung long long de tranh tran so khi lay tri tuyet doi cua INT_MIN
        long long lval = std::llabs(static_cast<long long>(arr[left]));
        long long rval = std::llabs(static_cast<long long>(arr[right]));

        if (lval == rval) {
            ++count;
            int origLeft = arr[left];
            int origRight = arr[right];
            // Bo qua tat ca cac phan tu trung lap o hai dau
            while (left <= right && arr[left] == origLeft) {
                ++left;
            }
            while (left <= right && arr[right] == origRight) {
                --right;
            }
        } else if (lval > rval) {
            ++count;
            int origLeft = arr[left];
            while (left <= right && arr[left] == origLeft) {
                ++left;
            }
        } else {
            ++count;
            int origRight = arr[right];
            while (left <= right && arr[right] == origRight) {
                --right;
            }
        }
    }

    return count;
}

static void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << arr[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co so am, so 0, so duong va trung lap
    {
        std::vector<int> arr = {-1, -1, 0, 1, 1, 1};
        int expected = 2; // |0|, |1|
        int output = countDistinctAbsoluteValues(arr);

        std::cout << "Test 1 | Input: ";
        printArray(arr);
        std::cout << " | Output: " << output << " | Expected: " << expected << "\n";

        assert(output == expected);
    }

    // Test 2: Mang rong va mang 1 phan tu
    {
        std::vector<int> emptyArr = {};
        int outEmpty = countDistinctAbsoluteValues(emptyArr);
        std::cout << "Test 2a | Input: [] | Output: " << outEmpty << " | Expected: 0\n";
        assert(outEmpty == 0);

        std::vector<int> singleArr = {-7};
        int outSingle = countDistinctAbsoluteValues(singleArr);
        std::cout << "Test 2b | Input: [-7] | Output: " << outSingle << " | Expected: 1\n";
        assert(outSingle == 1);
    }

    // Test 3: Mang co ca so am doi xung va khong doi xung, bao gom INT_MIN
    {
        std::vector<int> arr = {INT_MIN, -5, -3, -3, 0, 2, 3, 5, 10};
        // Cac tri tuyet doi phan biet: 2147483648, 10, 5, 3, 2, 0 -> 6 gia tri
        int expected = 6;
        int output = countDistinctAbsoluteValues(arr);

        std::cout << "Test 3 | Input: [INT_MIN, -5, -3, -3, 0, 2, 3, 5, 10]"
                  << " | Output: " << output << " | Expected: " << expected << "\n";

        assert(output == expected);
    }

    // Test 4: Tat ca phan tu giong nhau
    {
        std::vector<int> arr = {-4, -4, -4, -4};
        int expected = 1;
        int output = countDistinctAbsoluteValues(arr);

        std::cout << "Test 4 | Input: ";
        printArray(arr);
        std::cout << " | Output: " << output << " | Expected: " << expected << "\n";

        assert(output == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
