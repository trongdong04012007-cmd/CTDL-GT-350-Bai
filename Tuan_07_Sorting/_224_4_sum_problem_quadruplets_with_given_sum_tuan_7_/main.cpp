#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Kiem tra va tim mot bo 4 phan tu co tong bang target (Sorting + Two Pointers)
bool findQuadruplet(std::vector<int> nums, long long target, std::vector<int>& out) {
    out.clear();
    int n = static_cast<int>(nums.size());
    if (n < 4) {
        return false;
    }

    // Sap xep mang tang dan de ap dung ky thuat hai con tro
    std::sort(nums.begin(), nums.end());

    for (int i = 0; i < n - 3; ++i) {
        // Cat tia som neu tong nho nhat da vuot qua target
        long long minSum = static_cast<long long>(nums[i]) + nums[i + 1] + nums[i + 2] + nums[i + 3];
        if (minSum > target) {
            break;
        }
        // Bo qua nums[i] neu tong lon nhat voi nums[i] van nho hon target
        long long maxSum = static_cast<long long>(nums[i]) + nums[n - 3] + nums[n - 2] + nums[n - 1];
        if (maxSum < target) {
            continue;
        }

        for (int j = i + 1; j < n - 2; ++j) {
            int left = j + 1;
            int right = n - 1;
            long long twoSum = static_cast<long long>(nums[i]) + nums[j];

            while (left < right) {
                long long sum = twoSum + nums[left] + nums[right];
                if (sum == target) {
                    out.push_back(nums[i]);
                    out.push_back(nums[j]);
                    out.push_back(nums[left]);
                    out.push_back(nums[right]);
                    return true;
                } else if (sum < target) {
                    ++left;
                } else {
                    --right;
                }
            }
        }
    }

    return false;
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

// Xac minh bo 4 tim duoc la hop le: dung 4 phan tu tu nums va tong bang target
bool isValidQuadruplet(std::vector<int> nums, long long target, const std::vector<int>& quad) {
    if (quad.size() != 4) {
        return false;
    }
    long long sum = 0;
    for (size_t i = 0; i < quad.size(); ++i) {
        sum += quad[i];
        std::vector<int>::iterator it = std::find(nums.begin(), nums.end(), quad[i]);
        if (it == nums.end()) {
            return false;
        }
        nums.erase(it);
    }
    return sum == target;
}

int main() {
    // Test 1: Truong hop co ban co nghiem
    {
        std::vector<int> nums = {2, 7, 4, 0, 9, 5, 1, 3};
        long long target = 20;
        std::vector<int> quad;
        bool found = findQuadruplet(nums, target, quad);

        std::cout << "Test 1 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target
                  << " | Output: " << (found ? "true " : "false ");
        if (found) {
            printVector(quad);
        }
        std::cout << " | Expected: true (valid quadruplet summing to 20)\n";

        assert(found == true);
        assert(isValidQuadruplet(nums, target, quad));
    }

    // Test 2: Truong hop khong ton tai bo 4 thoa man
    {
        std::vector<int> nums = {1, 2, 3, 4, 5};
        long long target = 50;
        std::vector<int> quad;
        bool found = findQuadruplet(nums, target, quad);

        std::cout << "Test 2 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target
                  << " | Output: " << (found ? "true" : "false")
                  << " | Expected: false\n";

        assert(found == false);
        assert(quad.empty());
    }

    // Test 3: Truong hop bien (it hon 4 phan tu)
    {
        std::vector<int> nums = {5, 5, 5};
        long long target = 15;
        std::vector<int> quad;
        bool found = findQuadruplet(nums, target, quad);

        std::cout << "Test 3 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target
                  << " | Output: " << (found ? "true" : "false")
                  << " | Expected: false\n";

        assert(found == false);
        assert(quad.empty());
    }

    // Test 4: Truong hop so am va so trung lap
    {
        std::vector<int> nums = {-5, -1, 0, 2, 2, -3, 4};
        long long target = -4;
        std::vector<int> quad;
        bool found = findQuadruplet(nums, target, quad);

        std::cout << "Test 4 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target
                  << " | Output: " << (found ? "true " : "false ");
        if (found) {
            printVector(quad);
        }
        std::cout << " | Expected: true (valid quadruplet summing to -4)\n";

        assert(found == true);
        assert(isValidQuadruplet(nums, target, quad));
    }

    std::cout << "All tests passed!\n";
    return 0;
}
