#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// Tim tat ca cac cap gia tri duy nhat (a, b) voi a <= b sao cho b - a == k (k >= 0)
std::vector<std::pair<int, int> > findPairsWithDifference(const std::vector<int>& nums, int k) {
    std::vector<std::pair<int, int> > pairs;
    if (k < 0 || nums.size() < 2) {
        return pairs;
    }

    // Dem tan suat xuat hien cua moi gia tri trong mang
    std::unordered_map<int, int> freq;
    for (size_t i = 0; i < nums.size(); ++i) {
        ++freq[nums[i]];
    }

    for (std::unordered_map<int, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        int val = it->first;
        int count = it->second;

        if (k == 0) {
            // Voi k == 0, can it nhat 2 phan tu co cung gia tri
            if (count >= 2) {
                pairs.push_back(std::make_pair(val, val));
            }
        } else {
            // Chi kiem tra val + k de moi cap duoc ghi nhan dung mot lan
            long long target = static_cast<long long>(val) + k;
            if (target <= 2147483647LL && target >= -2147483648LL) {
                if (freq.find(static_cast<int>(target)) != freq.end()) {
                    pairs.push_back(std::make_pair(val, static_cast<int>(target)));
                }
            }
        }
    }

    // Sap xep ket qua de thu tu in ra va kiem thu on dinh
    std::sort(pairs.begin(), pairs.end());
    return pairs;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void printPairs(const std::vector<std::pair<int, int> >& pairs) {
    std::cout << "[";
    for (size_t i = 0; i < pairs.size(); ++i) {
        std::cout << "(" << pairs[i].first << ", " << pairs[i].second << ")";
        if (i + 1 < pairs.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co nhieu phan tu trung lap voi k > 0
    {
        std::vector<int> nums = {1, 5, 2, 2, 2, 5, 5, 4};
        int k = 3;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(1, 4),
            std::make_pair(2, 5)
        };
        std::vector<std::pair<int, int> > output = findPairsWithDifference(nums, k);

        std::cout << "Test 1\nInput: nums = ";
        printVector(nums);
        std::cout << ", k = " << k << "\nOutput: ";
        printPairs(output);
        std::cout << "\nExpected: ";
        printPairs(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 2: Truong hop dac biet k = 0 (dem cac gia tri xuat hien >= 2 lan)
    {
        std::vector<int> nums = {1, 5, 2, 2, 5, 3};
        int k = 0;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(2, 2),
            std::make_pair(5, 5)
        };
        std::vector<std::pair<int, int> > output = findPairsWithDifference(nums, k);

        std::cout << "Test 2\nInput: nums = ";
        printVector(nums);
        std::cout << ", k = " << k << "\nOutput: ";
        printPairs(output);
        std::cout << "\nExpected: ";
        printPairs(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 3: Mang co so am, va truong hop bien khong co cap nao
    {
        std::vector<int> numsNeg = {-4, -1, 2, 5};
        int kNeg = 3;
        std::vector<std::pair<int, int> > expectedNeg = {
            std::make_pair(-4, -1),
            std::make_pair(-1, 2),
            std::make_pair(2, 5)
        };
        std::vector<std::pair<int, int> > outputNeg = findPairsWithDifference(numsNeg, kNeg);

        std::cout << "Test 3\nInput: nums = ";
        printVector(numsNeg);
        std::cout << ", k = " << kNeg << "\nOutput: ";
        printPairs(outputNeg);
        std::cout << "\nExpected: ";
        printPairs(expectedNeg);
        std::cout << "\n\n";

        assert(outputNeg == expectedNeg);

        std::vector<std::pair<int, int> > emptyExpected;
        assert(findPairsWithDifference(std::vector<int>{1, 2, 3}, 10) == emptyExpected);
        assert(findPairsWithDifference(std::vector<int>{5}, 0) == emptyExpected);
        assert(findPairsWithDifference(std::vector<int>{1, 2, 3}, -1) == emptyExpected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
