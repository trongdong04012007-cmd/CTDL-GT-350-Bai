#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

typedef std::vector<std::vector<int> > Partition3;

// Quay lui tim tat ca cac cach phan hoach tap hop S thanh 3 tap con khong rong
// co tong bang nhau (= totalSum / 3).
// Su dung pha doi xung (symmetry breaking): chi thu dat phan tu vao tap con
// rong dau tien va dung lai, nham tranh sinh cac hoan vi trung lap cua 3 tap con.
void backtrackPartitions(const std::vector<int>& nums, int idx, int target,
                         bool allowNegative, std::vector<int>& subsetSums,
                         Partition3& current, std::vector<Partition3>& results) {
    int n = static_cast<int>(nums.size());
    if (idx == n) {
        if (subsetSums[0] == target && subsetSums[1] == target &&
            subsetSums[2] == target && !current[0].empty() &&
            !current[1].empty() && !current[2].empty()) {
            results.push_back(current);
        }
        return;
    }

    int val = nums[idx];
    for (int k = 0; k < 3; ++k) {
        // Cat tia khi tat ca phan tu deu khong am
        if (!allowNegative && subsetSums[k] + val > target) {
            // Neu tap k dang rong ma khong chua noi val thi cac tap rong sau cung vay
            if (current[k].empty()) {
                break;
            }
            continue;
        }

        bool wasEmpty = current[k].empty();

        current[k].push_back(val);
        subsetSums[k] += val;

        backtrackPartitions(nums, idx + 1, target, allowNegative,
                            subsetSums, current, results);

        subsetSums[k] -= val;
        current[k].pop_back();

        // Pha doi xung: khong thu dat cung phan tu vao tap rong tiep theo
        if (wasEmpty) {
            break;
        }
    }
}

std::vector<Partition3> findAll3Partitions(const std::vector<int>& nums) {
    std::vector<Partition3> results;
    if (nums.size() < 3) {
        return results;
    }

    int totalSum = std::accumulate(nums.begin(), nums.end(), 0);
    if (totalSum % 3 != 0) {
        return results;
    }

    int target = totalSum / 3;
    bool allowNegative = false;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (nums[i] < 0) {
            allowNegative = true;
            break;
        }
    }

    // Sap xep giam dan khi tat ca phan tu >= 0 de cat tia nhanh hon
    std::vector<int> sortedNums = nums;
    if (!allowNegative) {
        std::sort(sortedNums.rbegin(), sortedNums.rend());
        if (sortedNums[0] > target) {
            return results;
        }
    }

    std::vector<int> subsetSums(3, 0);
    Partition3 current(3);
    backtrackPartitions(sortedNums, 0, target, allowNegative,
                        subsetSums, current, results);
    return results;
}

void printVector(const std::vector<int>& arr) {
    std::cout << "{";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "}";
}

void printPartitions(const std::vector<Partition3>& partitions) {
    if (partitions.empty()) {
        std::cout << "    (No valid 3-partition)\n";
        return;
    }
    for (size_t p = 0; p < partitions.size(); ++p) {
        std::cout << "    Partition " << (p + 1) << ": ";
        printVector(partitions[p][0]);
        std::cout << ", ";
        printVector(partitions[p][1]);
        std::cout << ", ";
        printVector(partitions[p][2]);
        std::cout << "\n";
    }
}

void verifyPartitions(const std::vector<Partition3>& partitions,
                      const std::vector<int>& original) {
    int totalSum = std::accumulate(original.begin(), original.end(), 0);
    int target = totalSum / 3;
    std::vector<int> expectedSorted = original;
    std::sort(expectedSorted.begin(), expectedSorted.end());

    for (size_t p = 0; p < partitions.size(); ++p) {
        std::vector<int> combined;
        for (int k = 0; k < 3; ++k) {
            assert(!partitions[p][k].empty());
            int s = std::accumulate(partitions[p][k].begin(),
                                    partitions[p][k].end(), 0);
            assert(s == target);
            combined.insert(combined.end(), partitions[p][k].begin(),
                            partitions[p][k].end());
        }
        std::sort(combined.begin(), combined.end());
        assert(combined == expectedSorted);
    }
}

int main() {
    // Test 1: Tap co ban {7, 3, 2, 1, 5, 4, 8}, tong = 30, moi nhom = 10 -> 1 phan hoach
    {
        std::vector<int> nums = {7, 3, 2, 1, 5, 4, 8};
        std::vector<Partition3> res = findAll3Partitions(nums);

        std::cout << "Test 1:\n";
        std::cout << "  Input: ";
        printVector(nums);
        std::cout << "\n  Output (" << res.size() << " partition):\n";
        printPartitions(res);
        std::cout << "  Expected: 1 valid 3-partition (sum = 10 each)\n\n";

        assert(res.size() == 1);
        verifyPartitions(res, nums);
    }

    // Test 2: Tap {1, 2, 3, 4, 5, 6, 7, 8}, tong = 36, moi nhom = 12 -> 3 phan hoach
    {
        std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8};
        std::vector<Partition3> res = findAll3Partitions(nums);

        std::cout << "Test 2:\n";
        std::cout << "  Input: ";
        printVector(nums);
        std::cout << "\n  Output (" << res.size() << " partitions):\n";
        printPartitions(res);
        std::cout << "  Expected: 3 valid 3-partitions (sum = 12 each)\n\n";

        assert(res.size() == 3);
        verifyPartitions(res, nums);
    }

    // Test 3: Truong hop khong the phan hoach va truong hop bien
    {
        std::vector<int> notDivisible = {3, 1, 1, 2, 2, 1}; // tong = 10
        std::vector<int> tooFew = {3, 3};                    // < 3 phan tu
        std::vector<int> threeEqual = {4, 4, 4};             // 1 phan hoach
        std::vector<int> withNegatives = {5, -2, 3, 0, 2, 1}; // tong = 9, target = 3 -> {5,-2}, {3}, {0,2,1}

        std::vector<Partition3> resNotDiv = findAll3Partitions(notDivisible);
        std::vector<Partition3> resTooFew = findAll3Partitions(tooFew);
        std::vector<Partition3> resThreeEqual = findAll3Partitions(threeEqual);
        std::vector<Partition3> resNeg = findAll3Partitions(withNegatives);

        std::cout << "Test 3:\n";
        std::cout << "  Input: {3,1,1,2,2,1}, {3,3}, {4,4,4}, {5,-2,3,0,2,1}\n";
        std::cout << "  Output counts: " << resNotDiv.size() << ", "
                  << resTooFew.size() << ", " << resThreeEqual.size()
                  << ", " << resNeg.size() << "\n";
        std::cout << "  Partitions for {5,-2,3,0,2,1}:\n";
        printPartitions(resNeg);
        std::cout << "  Expected counts: 0, 0, 1, >=1\n\n";

        assert(resNotDiv.empty());
        assert(resTooFew.empty());
        assert(resThreeEqual.size() == 1);
        assert(!resNeg.empty());
        verifyPartitions(resThreeEqual, threeEqual);
        verifyPartitions(resNeg, withNegatives);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
