#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tim mot cap chi so (i, j) sao cho nums[i] + nums[j] == target bang Sap xep + Hai con tro.
// Tra ve {-1, -1} neu khong tim thay.
std::pair<int, int> findPairWithSum(const std::vector<int>& nums, int target) {
    int n = (int)nums.size();
    if (n < 2) {
        return std::make_pair(-1, -1);
    }

    // Luu (gia tri, chi so goc) de sau khi sap xep van tra ve duoc vi tri ban dau
    std::vector<std::pair<int, int> > arr;
    arr.reserve((size_t)n);
    for (int i = 0; i < n; ++i) {
        arr.push_back(std::make_pair(nums[i], i));
    }

    std::sort(arr.begin(), arr.end());

    int low = 0;
    int high = n - 1;
    while (low < high) {
        long long sum = (long long)arr[low].first + (long long)arr[high].first;
        if (sum == target) {
            int idx1 = arr[low].second;
            int idx2 = arr[high].second;
            if (idx1 > idx2) {
                std::swap(idx1, idx2);
            }
            return std::make_pair(idx1, idx2);
        } else if (sum < target) {
            ++low;
        } else {
            --high;
        }
    }

    return std::make_pair(-1, -1);
}

int main() {
    // Test 1: Mang co ban chua cap so co tong bang target = 10
    {
        std::vector<int> nums = {8, 7, 2, 5, 3, 1};
        int target = 10;
        std::pair<int, int> res = findPairWithSum(nums, target);
        std::cout << "Test 1: nums = [8, 7, 2, 5, 3, 1], target = 10\n";
        std::cout << "Output indices: (" << res.first << ", " << res.second
                  << ") -> values (" << nums[res.first] << ", " << nums[res.second] << ")\n";
        std::cout << "Expected: valid pair summing to 10\n\n";
        assert(res.first != -1 && res.second != -1 && res.first != res.second);
        assert(nums[res.first] + nums[res.second] == target);
    }

    // Test 2: Mang co so am va phan tu trung lap
    {
        std::vector<int> nums = {-4, 5, -1, 5, 10, -6};
        int target = 10;
        std::pair<int, int> res = findPairWithSum(nums, target);
        std::cout << "Test 2: nums = [-4, 5, -1, 5, 10, -6], target = 10\n";
        std::cout << "Output indices: (" << res.first << ", " << res.second
                  << ") -> values (" << nums[res.first] << ", " << nums[res.second] << ")\n";
        std::cout << "Expected: pair (1, 3) -> (5, 5)\n\n";
        assert(res.first == 1 && res.second == 3);
        assert(nums[res.first] + nums[res.second] == target);
    }

    // Test 3: Truong hop khong co cap nao thoa man va mang rong / 1 phan tu
    {
        std::vector<int> nums = {5, 2, 6, 8, 1, 9};
        std::pair<int, int> res1 = findPairWithSum(nums, 12);
        std::pair<int, int> res2 = findPairWithSum(std::vector<int>(), 0);
        std::pair<int, int> res3 = findPairWithSum(std::vector<int>(1, 7), 7);

        std::cout << "Test 3: No pair (target=12), empty array, 1-element array\n";
        std::cout << "Output: (" << res1.first << ", " << res1.second << "), ("
                  << res2.first << ", " << res2.second << "), ("
                  << res3.first << ", " << res3.second << ")\n";
        std::cout << "Expected: (-1, -1) for all three\n\n";
        assert(res1 == std::make_pair(-1, -1));
        assert(res2 == std::make_pair(-1, -1));
        assert(res3 == std::make_pair(-1, -1));
    }

    std::cout << "All tests passed!\n";
    return 0;
}
