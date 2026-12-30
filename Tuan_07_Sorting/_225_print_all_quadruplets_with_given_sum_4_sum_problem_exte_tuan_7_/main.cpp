#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Tim tat ca cac bo 4 phan tu phan biet (khong trung lap bo) co tong bang target
std::vector<std::vector<int> > findAllQuadruplets(std::vector<int> nums, long long target) {
    std::vector<std::vector<int> > result;
    int n = static_cast<int>(nums.size());
    if (n < 4) {
        return result;
    }

    // Sap xep tang dan de dung hai con tro va loai bo trung lap hieu qua
    std::sort(nums.begin(), nums.end());

    for (int i = 0; i < n - 3; ++i) {
        // Bo qua gia tri trung lap cho phan tu thu nhat
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }
        long long minSumI = static_cast<long long>(nums[i]) + nums[i + 1] + nums[i + 2] + nums[i + 3];
        if (minSumI > target) {
            break;
        }
        long long maxSumI = static_cast<long long>(nums[i]) + nums[n - 3] + nums[n - 2] + nums[n - 1];
        if (maxSumI < target) {
            continue;
        }

        for (int j = i + 1; j < n - 2; ++j) {
            // Bo qua gia tri trung lap cho phan tu thu hai
            if (j > i + 1 && nums[j] == nums[j - 1]) {
                continue;
            }
            long long minSumJ = static_cast<long long>(nums[i]) + nums[j] + nums[j + 1] + nums[j + 2];
            if (minSumJ > target) {
                break;
            }
            long long maxSumJ = static_cast<long long>(nums[i]) + nums[j] + nums[n - 2] + nums[n - 1];
            if (maxSumJ < target) {
                continue;
            }

            int left = j + 1;
            int right = n - 1;
            long long twoSum = static_cast<long long>(nums[i]) + nums[j];

            while (left < right) {
                long long sum = twoSum + nums[left] + nums[right];
                if (sum == target) {
                    std::vector<int> quad(4);
                    quad[0] = nums[i];
                    quad[1] = nums[j];
                    quad[2] = nums[left];
                    quad[3] = nums[right];
                    result.push_back(quad);

                    // Di chuyen hai con tro qua cac gia tri trung lap
                    int leftVal = nums[left];
                    int rightVal = nums[right];
                    while (left < right && nums[left] == leftVal) {
                        ++left;
                    }
                    while (left < right && nums[right] == rightVal) {
                        --right;
                    }
                } else if (sum < target) {
                    ++left;
                } else {
                    --right;
                }
            }
        }
    }

    return result;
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

void printQuadruplets(const std::vector<std::vector<int> >& quads) {
    std::cout << "[";
    for (size_t i = 0; i < quads.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        printVector(quads[i]);
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co nhieu phan tu trung lap, nhieu bo tu hop le
    {
        std::vector<int> nums = {1, 0, -1, 0, -2, 2};
        long long target = 0;
        std::vector<std::vector<int> > out = findAllQuadruplets(nums, target);
        std::vector<std::vector<int> > expected = {
            {-2, -1, 1, 2},
            {-2, 0, 0, 2},
            {-1, 0, 0, 1}
        };

        std::cout << "Test 1 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target << " | Output: ";
        printQuadruplets(out);
        std::cout << " | Expected: ";
        printQuadruplets(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 2: Mang toan cac so giong nhau
    {
        std::vector<int> nums = {2, 2, 2, 2, 2};
        long long target = 8;
        std::vector<std::vector<int> > out = findAllQuadruplets(nums, target);
        std::vector<std::vector<int> > expected = {
            {2, 2, 2, 2}
        };

        std::cout << "Test 2 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target << " | Output: ";
        printQuadruplets(out);
        std::cout << " | Expected: ";
        printQuadruplets(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 3: Mang rong hoac khong co bo tu nao thoa man
    {
        std::vector<int> nums = {1, 2, 3, 4};
        long long target = 20;
        std::vector<std::vector<int> > out = findAllQuadruplets(nums, target);
        std::vector<std::vector<int> > expected;

        std::cout << "Test 3 | Input: ";
        printVector(nums);
        std::cout << ", target = " << target << " | Output: ";
        printQuadruplets(out);
        std::cout << " | Expected: ";
        printQuadruplets(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
