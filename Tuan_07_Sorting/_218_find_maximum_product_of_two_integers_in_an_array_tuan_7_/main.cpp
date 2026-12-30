#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

struct MaxProductResult {
    long long product;
    int first;
    int second;
};

// Tim cap hai so nguyen co tich lon nhat trong mang bang mot luot duyet O(n)
MaxProductResult findMaxProduct(const std::vector<int>& nums) {
    assert(nums.size() >= 2);

    int max1 = INT_MIN;
    int max2 = INT_MIN;
    int min1 = INT_MAX;
    int min2 = INT_MAX;

    for (size_t i = 0; i < nums.size(); ++i) {
        int val = nums[i];

        // Cap nhat hai gia tri lon nhat
        if (val > max1) {
            max2 = max1;
            max1 = val;
        } else if (val > max2) {
            max2 = val;
        }

        // Cap nhat hai gia tri nho nhat (xet tich cua hai so am)
        if (val < min1) {
            min2 = min1;
            min1 = val;
        } else if (val < min2) {
            min2 = val;
        }
    }

    long long prodMax = static_cast<long long>(max1) * static_cast<long long>(max2);
    long long prodMin = static_cast<long long>(min1) * static_cast<long long>(min2);

    MaxProductResult res;
    if (prodMax >= prodMin) {
        res.product = prodMax;
        res.first = max2;
        res.second = max1;
    } else {
        res.product = prodMin;
        res.first = min1;
        res.second = min2;
    }
    return res;
}

static void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

static void runTest(int testId,
                    const std::vector<int>& nums,
                    long long expectedProduct,
                    int expectedA,
                    int expectedB) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVec(nums);
    std::cout << "\n";

    MaxProductResult res = findMaxProduct(nums);

    std::cout << "  Output  : product = " << res.product
              << ", pair = (" << res.first << ", " << res.second << ")\n";
    std::cout << "  Expected: product = " << expectedProduct
              << ", pair = (" << expectedA << ", " << expectedB << ")\n\n";

    assert(res.product == expectedProduct);
    assert(static_cast<long long>(res.first) * static_cast<long long>(res.second) == expectedProduct);
    assert((res.first == expectedA && res.second == expectedB) ||
           (res.first == expectedB && res.second == expectedA));
}

int main() {
    // Test 1: Mang co ca so am va so duong, tich hai so am lon hon (40 > 30)
    runTest(1, {-10, -4, 5, 6, -2}, 40LL, -10, -4);

    // Test 2: Mang chi gom so duong co phan tu trung lap
    runTest(2, {4, 7, 2, 7, 1}, 49LL, 7, 7);

    // Test 3: Mang chi co dung 2 phan tu (1 am, 1 duong)
    runTest(3, {-5, 4}, -20LL, -5, 4);

    // Test 4: Mang co gia tri lon de kiem tra tran so 32-bit
    runTest(4, {100000, -100000, 100000, 0}, 10000000000LL, 100000, 100000);

    std::cout << "All tests passed!\n";
    return 0;
}
