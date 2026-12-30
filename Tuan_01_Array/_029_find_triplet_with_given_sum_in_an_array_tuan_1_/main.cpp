#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Tim tat ca cac bo ba phan tu khac nhau co tong bang target
std::vector<std::vector<int> > findAllTriplets(std::vector<int> nums, long long target) {
    std::vector<std::vector<int> > result;
    int n = static_cast<int>(nums.size());
    if (n < 3) {
        return result;
    }

    // Sap xep mang tang dan de ap dung ky thuat hai con tro
    std::sort(nums.begin(), nums.end());

    for (int i = 0; i < n - 2; ++i) {
        // Bo qua phan tu trung lap cho vi tri thu nhat
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = n - 1;

        while (left < right) {
            long long currentSum = static_cast<long long>(nums[i]) + nums[left] + nums[right];

            if (currentSum == target) {
                std::vector<int> triplet(3);
                triplet[0] = nums[i];
                triplet[1] = nums[left];
                triplet[2] = nums[right];
                result.push_back(triplet);

                // Bo qua cac gia tri trung lap o hai dau
                int leftVal = nums[left];
                int rightVal = nums[right];
                while (left < right && nums[left] == leftVal) {
                    ++left;
                }
                while (left < right && nums[right] == rightVal) {
                    --right;
                }
            } else if (currentSum < target) {
                ++left;
            } else {
                --right;
            }
        }
    }

    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void printTriplets(const std::vector<std::vector<int> >& triplets) {
    std::cout << "[";
    for (size_t i = 0; i < triplets.size(); ++i) {
        printVector(triplets[i]);
        if (i + 1 < triplets.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban co nhieu bo ba hop le
    {
        std::vector<int> nums = {2, 7, 4, 0, 9, 5, 1, 3};
        long long target = 6;
        std::vector<std::vector<int> > expected = {
            {0, 1, 5},
            {0, 2, 4},
            {1, 2, 3}
        };
        std::vector<std::vector<int> > output = findAllTriplets(nums, target);

        std::cout << "Test 1\nInput: nums = ";
        printVector(nums);
        std::cout << ", target = " << target << "\nOutput: ";
        printTriplets(output);
        std::cout << "\nExpected: ";
        printTriplets(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 2: Mang co so am va phan tu trung lap
    {
        std::vector<int> nums = {-1, 0, 1, 2, -1, -4};
        long long target = 0;
        std::vector<std::vector<int> > expected = {
            {-1, -1, 2},
            {-1, 0, 1}
        };
        std::vector<std::vector<int> > output = findAllTriplets(nums, target);

        std::cout << "Test 2\nInput: nums = ";
        printVector(nums);
        std::cout << ", target = " << target << "\nOutput: ";
        printTriplets(output);
        std::cout << "\nExpected: ";
        printTriplets(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 3: Truong hop bien (it hon 3 phan tu va khong tim thay bo ba nao)
    {
        std::vector<int> numsShort = {1, 2};
        long long targetShort = 3;
        std::vector<std::vector<int> > expectedEmpty;
        std::vector<std::vector<int> > outputShort = findAllTriplets(numsShort, targetShort);

        std::cout << "Test 3\nInput: nums = ";
        printVector(numsShort);
        std::cout << ", target = " << targetShort << "\nOutput: ";
        printTriplets(outputShort);
        std::cout << "\nExpected: ";
        printTriplets(expectedEmpty);
        std::cout << "\n\n";

        assert(outputShort == expectedEmpty);

        std::vector<int> numsNoMatch = {1, 2, 3, 4};
        long long targetNoMatch = 20;
        std::vector<std::vector<int> > outputNoMatch = findAllTriplets(numsNoMatch, targetNoMatch);
        assert(outputNoMatch == expectedEmpty);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
