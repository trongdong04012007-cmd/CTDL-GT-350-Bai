#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Tim bo ba phan tu co tich nho nhat trong mang (duyet 1 lan O(n))
bool findMinProductTriplet(const std::vector<int>& nums, std::vector<int>& triplet, long long& minProduct) {
    triplet.clear();
    if (nums.size() < 3) {
        return false;
    }

    // Luu 3 gia tri nho nhat va 2 gia tri lon nhat
    long long min1 = LLONG_MAX, min2 = LLONG_MAX, min3 = LLONG_MAX;
    long long max1 = LLONG_MIN, max2 = LLONG_MIN;

    for (size_t i = 0; i < nums.size(); ++i) {
        long long x = nums[i];
        if (x < min1) {
            min3 = min2;
            min2 = min1;
            min1 = x;
        } else if (x < min2) {
            min3 = min2;
            min2 = x;
        } else if (x < min3) {
            min3 = x;
        }

        if (x > max1) {
            max2 = max1;
            max1 = x;
        } else if (x > max2) {
            max2 = x;
        }
    }

    long long prodBottom3 = min1 * min2 * min3;
    long long prodMinTwoMax = min1 * max1 * max2;

    if (prodBottom3 <= prodMinTwoMax) {
        minProduct = prodBottom3;
        triplet.push_back(static_cast<int>(min1));
        triplet.push_back(static_cast<int>(min2));
        triplet.push_back(static_cast<int>(min3));
    } else {
        minProduct = prodMinTwoMax;
        triplet.push_back(static_cast<int>(min1));
        triplet.push_back(static_cast<int>(max2));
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
    // Test 1: Mot so am ket hop voi hai so duong lon nhat
    {
        std::vector<int> nums = {4, -1, 3, 5, 9};
        std::vector<int> triplet;
        long long prod = 0;
        bool ok = findMinProductTriplet(nums, triplet, prod);

        std::cout << "Test 1 | Input: ";
        printVector(nums);
        std::cout << " | Output: minProduct = " << prod << ", triplet = ";
        printVector(triplet);
        std::cout << " | Expected: minProduct = -45\n";

        assert(ok);
        assert(prod == -45LL);
        assert(static_cast<long long>(triplet[0]) * triplet[1] * triplet[2] == prod);
    }

    // Test 2: Toan so am (tich 3 so am nho nhat)
    {
        std::vector<int> nums = {-4, -2, -1, -5};
        std::vector<int> triplet;
        long long prod = 0;
        bool ok = findMinProductTriplet(nums, triplet, prod);

        std::cout << "Test 2 | Input: ";
        printVector(nums);
        std::cout << " | Output: minProduct = " << prod << ", triplet = ";
        printVector(triplet);
        std::cout << " | Expected: minProduct = -40\n";

        assert(ok);
        assert(prod == -40LL);
        assert(static_cast<long long>(triplet[0]) * triplet[1] * triplet[2] == prod);
    }

    // Test 3: Toan so duong va truong hop bien it hon 3 phan tu
    {
        std::vector<int> numsPos = {1, 2, 3, 4};
        std::vector<int> triplet;
        long long prod = 0;
        bool okPos = findMinProductTriplet(numsPos, triplet, prod);

        std::cout << "Test 3a | Input: ";
        printVector(numsPos);
        std::cout << " | Output: minProduct = " << prod
                  << " | Expected: minProduct = 6\n";
        assert(okPos);
        assert(prod == 6LL);

        std::vector<int> numsSmall = {-5, 2};
        bool okSmall = findMinProductTriplet(numsSmall, triplet, prod);

        std::cout << "Test 3b | Input: ";
        printVector(numsSmall);
        std::cout << " | Output: " << (okSmall ? "true" : "false")
                  << " | Expected: false\n";
        assert(!okSmall);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
