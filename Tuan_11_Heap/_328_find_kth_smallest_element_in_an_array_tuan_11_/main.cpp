#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

// Tim phan tu nho thu K (1-indexed) bang Max-Heap kich thuoc K
int findKthSmallest(const std::vector<int>& arr, int k) {
    assert(k >= 1 && k <= static_cast<int>(arr.size()));

    // Max-Heap luu K phan tu nho nhat da duyet; dinh Heap la phan tu lon nhat trong K phan tu do
    std::priority_queue<int> maxHeap;

    for (int i = 0; i < k; ++i) {
        maxHeap.push(arr[static_cast<size_t>(i)]);
    }

    for (size_t i = static_cast<size_t>(k); i < arr.size(); ++i) {
        if (arr[i] < maxHeap.top()) {
            maxHeap.pop();
            maxHeap.push(arr[i]);
        }
    }

    return maxHeap.top();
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
    // Test 1: Mang co ban voi so duong khong trung lap
    {
        std::vector<int> arr{7, 4, 6, 3, 9, 1};
        int k = 3;
        int expected = 4;
        int output = findKthSmallest(arr, k);

        std::cout << "Test 1\nInput: arr = ";
        printVector(arr);
        std::cout << ", K = " << k << "\nOutput: " << output
                  << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
    }

    // Test 2: Mang co so am, so 0 va gia tri trung lap
    {
        std::vector<int> arr{-5, -1, 0, -5, 3, 2};
        int k = 2;
        int expected = -5;
        int output = findKthSmallest(arr, k);

        std::cout << "Test 2\nInput: arr = ";
        printVector(arr);
        std::cout << ", K = " << k << "\nOutput: " << output
                  << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
        assert(findKthSmallest(arr, 4) == 0);
    }

    // Test 3: Truong hop bien (K = 1 tren mang 1 phan tu va K = N)
    {
        std::vector<int> arr{5, 2, 8, 1};
        int k = 4;
        int expected = 8;
        int output = findKthSmallest(arr, k);

        std::cout << "Test 3\nInput: arr = ";
        printVector(arr);
        std::cout << ", K = " << k << "\nOutput: " << output
                  << "\nExpected: " << expected << "\n\n";
        assert(output == expected);

        std::vector<int> single{42};
        assert(findKthSmallest(single, 1) == 42);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
