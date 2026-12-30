#include <iostream>
#include <vector>
#include <unordered_map>
#include <random>
#include <cassert>

// Tra ve chi so cua phan tu xuat hien nhieu nhat voi xac suat dong deu
// Tra ve -1 neu mang rong
int findMaxOccurringIndex(const std::vector<int>& nums, std::mt19937& rng) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return -1;
    }

    // Buoc 1: Dem tan suat tung phan tu
    std::unordered_map<int, int> freq;
    for (int i = 0; i < n; ++i) {
        freq[nums[i]]++;
    }

    // Tim phan tu co tan suat lon nhat (uu tien xuat hien som nhat neu bang nhau)
    int maxElem = nums[0];
    int maxFreq = freq[nums[0]];
    for (int i = 1; i < n; ++i) {
        if (freq[nums[i]] > maxFreq) {
            maxFreq = freq[nums[i]];
            maxElem = nums[i];
        }
    }

    // Buoc 2: Chon ngau nhien deu lan xuat hien thu k (1 <= k <= maxFreq)
    std::uniform_int_distribution<int> dist(1, maxFreq);
    int k = dist(rng);

    for (int i = 0; i < n; ++i) {
        if (nums[i] == maxElem) {
            --k;
            if (k == 0) {
                return i;
            }
        }
    }

    return -1;
}

int main() {
    std::mt19937 rng(42);

    // Test 1: Phan tu 4 xuat hien 4 lan tai cac chi so 0, 4, 7, 11
    {
        std::vector<int> nums = {4, 3, 6, 8, 4, 6, 2, 4, 5, 9, 7, 4};
        std::unordered_map<int, int> indexCounts;
        const int trials = 10000;
        for (int t = 0; t < trials; ++t) {
            int idx = findMaxOccurringIndex(nums, rng);
            assert(idx == 0 || idx == 4 || idx == 7 || idx == 11);
            indexCounts[idx]++;
        }
        std::cout << "Test 1 | Input: [4, 3, 6, 8, 4, 6, 2, 4, 5, 9, 7, 4] | Counts (10000 trials): "
                  << "0->" << indexCounts[0] << ", 4->" << indexCounts[4]
                  << ", 7->" << indexCounts[7] << ", 11->" << indexCounts[11]
                  << " | Expected: ~2500 each\n";
        assert(indexCounts[0] > 2200 && indexCounts[0] < 2800);
        assert(indexCounts[4] > 2200 && indexCounts[4] < 2800);
        assert(indexCounts[7] > 2200 && indexCounts[7] < 2800);
        assert(indexCounts[11] > 2200 && indexCounts[11] < 2800);
    }

    // Test 2: Mang co 1 phan tu
    {
        std::vector<int> nums = {99};
        int idx = findMaxOccurringIndex(nums, rng);
        std::cout << "Test 2 | Input: [99] | Output: " << idx << " | Expected: 0\n";
        assert(idx == 0);
    }

    // Test 3: Tat ca phan tu giong nhau (so am)
    {
        std::vector<int> nums = {-5, -5, -5};
        std::vector<int> counts(3, 0);
        const int trials = 3000;
        for (int t = 0; t < trials; ++t) {
            int idx = findMaxOccurringIndex(nums, rng);
            assert(idx >= 0 && idx < 3);
            counts[idx]++;
        }
        std::cout << "Test 3 | Input: [-5, -5, -5] | Counts (3000 trials): "
                  << "0->" << counts[0] << ", 1->" << counts[1] << ", 2->" << counts[2]
                  << " | Expected: ~1000 each\n";
        assert(counts[0] > 850 && counts[0] < 1150);
        assert(counts[1] > 850 && counts[1] < 1150);
        assert(counts[2] > 850 && counts[2] < 1150);
    }

    // Test 4: Mang rong
    {
        std::vector<int> nums;
        int idx = findMaxOccurringIndex(nums, rng);
        std::cout << "Test 4 | Input: [] | Output: " << idx << " | Expected: -1\n";
        assert(idx == -1);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
