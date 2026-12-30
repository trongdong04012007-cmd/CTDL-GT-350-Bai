#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// Tim mang con lien tiep co do dai lon nhat voi tong bang target.
// Tra ve cap chi so {start, end}, hoac {-1, -1} neu khong ton tai.
std::pair<int, int> findMaxLengthSubarray(const std::vector<int>& nums, long long target) {
    // Luu chi so xuat hien DAU TIEN cua moi tong tien to (prefix sum)
    std::unordered_map<long long, int> first_seen;
    first_seen[0] = -1; // Khoi tao tong 0 tai chi so -1

    long long prefix_sum = 0;
    int max_len = 0;
    int best_start = -1;
    int best_end = -1;

    int n = static_cast<int>(nums.size());
    for (int i = 0; i < n; ++i) {
        prefix_sum += nums[i];

        // Kiem tra xem (prefix_sum - target) da tung xuat hien chua
        long long needed = prefix_sum - target;
        std::unordered_map<long long, int>::const_iterator it = first_seen.find(needed);
        if (it != first_seen.end()) {
            int len = i - it->second;
            if (len > max_len) {
                max_len = len;
                best_start = it->second + 1;
                best_end = i;
            }
        }

        // Chi luu lan xuat hien dau tien de toi da hoa do dai mang con
        if (first_seen.find(prefix_sum) == first_seen.end()) {
            first_seen[prefix_sum] = i;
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

void runTest(int test_id, const std::vector<int>& nums, long long target,
             int expected_len, const std::pair<int, int>& expected_range) {
    std::pair<int, int> res = findMaxLengthSubarray(nums, target);
    int actual_len = (res.first == -1) ? 0 : (res.second - res.first + 1);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: nums = ";
    printVector(nums);
    std::cout << ", target = " << target << "\n";
    std::cout << "  Output: range = [" << res.first << ", " << res.second
              << "], length = " << actual_len << "\n";
    std::cout << "  Expected: range = [" << expected_range.first << ", "
              << expected_range.second << "], length = " << expected_len << "\n";

    assert(actual_len == expected_len);
    assert(res == expected_range);
    if (res.first != -1) {
        long long sum_check = 0;
        for (int i = res.first; i <= res.second; ++i) {
            sum_check += nums[i];
        }
        assert(sum_check == target);
    }
}

int main() {
    // Test 1: Mang co ca so duong, am va so 0
    std::vector<int> t1 = {5, 6, -5, 5, 3, 5, 3, -2, 0};
    runTest(1, t1, 8, 4, std::make_pair(2, 5));

    // Test 2: Mang rong
    std::vector<int> t2;
    runTest(2, t2, 5, 0, std::make_pair(-1, -1));

    // Test 3: Mang toan so 0 voi target = 0
    std::vector<int> t3 = {0, 0, 0, 0};
    runTest(3, t3, 0, 4, std::make_pair(0, 3));

    // Test 4: Khong co mang con nao dat tong target
    std::vector<int> t4 = {-3, -2, -1};
    runTest(4, t4, 10, 0, std::make_pair(-1, -1));

    std::cout << "All tests passed!\n";
    return 0;
}
