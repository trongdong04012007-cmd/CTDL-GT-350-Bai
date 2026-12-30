#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct Triplet {
    int a;
    int b;
    int c;

    bool operator==(const Triplet& other) const {
        return a == other.a && b == other.b && c == other.c;
    }
};

// Tim tat ca cac bo ba gia tri phan biet (da sap xep tang dan) co tong <= target
std::vector<Triplet> findTripletsWithSumLE(std::vector<int> nums, long long target) {
    std::vector<Triplet> result;
    int n = static_cast<int>(nums.size());
    if (n < 3) {
        return result;
    }

    // Sap xep mang tang dan de ap dung ky thuat hai con tro
    std::sort(nums.begin(), nums.end());

    for (int i = 0; i <= n - 3; ++i) {
        // Bo qua phan tu trung lap cho vi tri thu nhat
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int low = i + 1;
        int high = n - 1;

        while (low < high) {
            long long currentSum = static_cast<long long>(nums[i]) + nums[low] + nums[high];
            if (currentSum > target) {
                --high;
            } else {
                // Moi k trong [low + 1 .. high] deu cho tong <= target
                for (int k = low + 1; k <= high; ++k) {
                    if (k > low + 1 && nums[k] == nums[k - 1]) {
                        continue;
                    }
                    Triplet t = {nums[i], nums[low], nums[k]};
                    result.push_back(t);
                }

                // Bo qua phan tu trung lap cho vi tri thu hai
                int currentLowVal = nums[low];
                while (low < high && nums[low] == currentLowVal) {
                    ++low;
                }
            }
        }
    }

    return result;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << (i + 1 < arr.size() ? ", " : "");
    }
    std::cout << "]";
}

void printTriplets(const std::vector<Triplet>& triplets) {
    std::cout << "[";
    for (std::size_t i = 0; i < triplets.size(); ++i) {
        std::cout << "(" << triplets[i].a << ", " << triplets[i].b << ", " << triplets[i].c << ")";
        if (i + 1 < triplets.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, long long target, const std::vector<Triplet>& expected) {
    std::vector<Triplet> output = findTripletsWithSumLE(nums, target);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : nums = ";
    printArray(nums);
    std::cout << ", target = " << target << "\n";
    std::cout << "  Output  : ";
    printTriplets(output);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printTriplets(expected);
    std::cout << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban voi mang chua sap xep
    runTest(1, {2, 7, 4, 9, 5, 1, 3}, 10, {
        {1, 2, 3}, {1, 2, 4}, {1, 2, 5}, {1, 2, 7},
        {1, 3, 4}, {1, 3, 5}, {1, 4, 5},
        {2, 3, 4}, {2, 3, 5}
    });

    // Test 2: Truong hop khong co bo ba nao thoa man
    runTest(2, {5, 6, 7}, 10, {});

    // Test 3: Truong hop co so am va phan tu trung lap
    runTest(3, {-2, 0, 1, 1, 2, -2}, 1, {
        {-2, -2, 0}, {-2, -2, 1}, {-2, -2, 2},
        {-2, 0, 1}, {-2, 0, 2},
        {-2, 1, 1}, {-2, 1, 2}
    });

    // Test 4: Truong hop bien mang it hon 3 phan tu
    runTest(4, {1, 2}, 5, {});

    std::cout << "All tests passed!\n";
    return 0;
}
