#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Tim bo ba phan tu co tich lon nhat trong mang (duyet 1 lan O(n))
bool findMaxProductTriplet(const std::vector<int>& nums, std::vector<int>& triplet, long long& maxProduct) {
    triplet.clear();
    if (nums.size() < 3) {
        return false;
    }

    // Luu 3 gia tri lon nhat va 2 gia tri nho nhat
    long long max1 = LLONG_MIN, max2 = LLONG_MIN, max3 = LLONG_MIN;
    long long min1 = LLONG_MAX, min2 = LLONG_MAX;

    for (size_t i = 0; i < nums.size(); ++i) {
        long long x = nums[i];
        if (x > max1) {
            max3 = max2;
            max2 = max1;
            max1 = x;
        } else if (x > max2) {
            max3 = max2;
            max2 = x;
        } else if (x > max3) {
            max3 = x;
        }

        if (x < min1) {
            min2 = min1;
            min1 = x;
        } else if (x < min2) {
            min2 = x;
        }
    }

    long long prodTop3 = max1 * max2 * max3;
    long long prodTwoNegMax = min1 * min2 * max1;

    if (prodTop3 >= prodTwoNegMax) {
        maxProduct = prodTop3;
        triplet.push_back(static_cast<int>(max1));
        triplet.push_back(static_cast<int>(max2));
        triplet.push_back(static_cast<int>(max3));
    } else {
        maxProduct = prodTwoNegMax;
        triplet.push_back(static_cast<int>(min1));
        triplet.push_back(static_cast<int>(min2));
        triplet.push_back(static_cast<int>(max1));
    }

    return true;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Co hai so am rat nho tao tich lon nhat
    {
        std::vector<int> nums = {-4, 1, -8, 9, 6};
        std::vector<int> triplet;
        long long prod = 0;
        bool ok = findMaxProductTriplet(nums, triplet, prod);

        std::cout << "Test 1 | Input: ";
        printVector(nums);
        std::cout << " | Output: maxProduct = " << prod << ", triplet = ";
        printVector(triplet);
        std::cout << " | Expected: maxProduct = 288\n";

        assert(ok);
        assert(prod == 288LL);
        assert(static_cast<long long>(triplet[0]) * triplet[1] * triplet[2] == prod);
    }

    // Test 2: Toan bo la so am
    {
        std::vector<int> nums = {-10, -3, -5, -6, -20};
        std::vector<int> triplet;
        long long prod = 0;
        bool ok = findMaxProductTriplet(nums, triplet, prod);

        std::cout << "Test 2 | Input: ";
        printVector(nums);
        std::cout << " | Output: maxProduct = " << prod << ", triplet = ";
        printVector(triplet);
        std::cout << " | Expected: maxProduct = -90\n";

        assert(ok);
        assert(prod == -90LL);
        assert(static_cast<long long>(triplet[0]) * triplet[1] * triplet[2] == prod);
    }

    // Test 3: Mang co dung 3 phan tu va mang nho hon 3 phan tu
    {
        std::vector<int> nums3 = {1, 7, 2};
        std::vector<int> triplet;
        long long prod = 0;
        bool ok3 = findMaxProductTriplet(nums3, triplet, prod);

        std::cout << "Test 3a | Input: ";
        printVector(nums3);
        std::cout << " | Output: maxProduct = " << prod
                  << " | Expected: maxProduct = 14\n";
        assert(ok3);
        assert(prod == 14LL);

        std::vector<int> nums2 = {10, 20};
        bool ok2 = findMaxProductTriplet(nums2, triplet, prod);

        std::cout << "Test 3b | Input: ";
        printVector(nums2);
        std::cout << " | Output: " << (ok2 ? "true" : "false")
                  << " | Expected: false\n";
        assert(!ok2);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
