#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// Tim mang con lien tiep dai nhat co so luong so 0 va so 1 bang nhau.
// Quy uoc doi 0 thanh -1, bai toan tro thanh tim mang con dai nhat co tong bang 0.
std::pair<int, int> findMaxEqualZeroOneSubarray(const std::vector<int>& nums) {
    std::unordered_map<int, int> first_seen;
    first_seen[0] = -1; // Tong 0 xuat hien truoc chi so 0

    int running_sum = 0;
    int max_len = 0;
    int best_start = -1;
    int best_end = -1;

    int n = static_cast<int>(nums.size());
    for (int i = 0; i < n; ++i) {
        // Coi 0 la -1, 1 la +1
        running_sum += (nums[i] == 0) ? -1 : 1;

        std::unordered_map<int, int>::const_iterator it = first_seen.find(running_sum);
        if (it != first_seen.end()) {
            int len = i - it->second;
            if (len > max_len) {
                max_len = len;
                best_start = it->second + 1;
                best_end = i;
            }
        } else {
            // Chi luu vi tri xuat hien dau tien cua running_sum
            first_seen[running_sum] = i;
        }
    }

    return std::make_pair(best_start, best_end);
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int test_id, const std::vector<int>& nums, int expected_len,
             const std::pair<int, int>& expected_range) {
    std::pair<int, int> res = findMaxEqualZeroOneSubarray(nums);
    int actual_len = (res.first == -1) ? 0 : (res.second - res.first + 1);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: nums = ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output: range = [" << res.first << ", " << res.second
              << "], length = " << actual_len << "\n";
    std::cout << "  Expected: range = [" << expected_range.first << ", "
              << expected_range.second << "], length = " << expected_len << "\n";

    assert(actual_len == expected_len);
    assert(res == expected_range);

    if (res.first != -1) {
        int count0 = 0;
        int count1 = 0;
        for (int i = res.first; i <= res.second; ++i) {
            if (nums[i] == 0) {
                ++count0;
            } else {
                ++count1;
            }
        }
        assert(count0 == count1);
    }
}

int main() {
    // Test 1: Mang nhi phan tong quat
    std::vector<int> t1 = {0, 0, 1, 0, 1, 0, 0};
    runTest(1, t1, 4, std::make_pair(1, 4));

    // Test 2: Mang rong
    std::vector<int> t2;
    runTest(2, t2, 0, std::make_pair(-1, -1));

    // Test 3: Mang chi chua mot loai gia tri (toan so 1)
    std::vector<int> t3 = {1, 1, 1, 1};
    runTest(3, t3, 0, std::make_pair(-1, -1));

    // Test 4: Toan bo mang co so 0 va 1 bang nhau
    std::vector<int> t4 = {0, 1, 0, 1, 1, 0};
    runTest(4, t4, 6, std::make_pair(0, 5));

    std::cout << "All tests passed!\n";
    return 0;
}
