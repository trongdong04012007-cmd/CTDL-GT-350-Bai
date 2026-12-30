#include <cassert>
#include <iostream>
#include <vector>

// Tim chi so cua phan tu 0 can thay bang 1 de tao day so 1 lien tiep dai nhat.
// Tra ve chi so cua so 0 tot nhat, hoac -1 neu mang khong chua so 0 nao.
int findIndexOfZeroToReplace(const std::vector<int>& nums) {
    int left = 0;          // Bien trai cua cua so truot (chua toi da mot so 0)
    int curr_zero = -1;    // Chi so cua so 0 duy nhat trong cua so hien tai
    int max_len = 0;       // Do dai day so 1 lon nhat tim duoc
    int best_zero_idx = -1;

    int n = static_cast<int>(nums.size());
    for (int right = 0; right < n; ++right) {
        if (nums[right] == 0) {
            // Day bien trai qua khoi so 0 truoc do de cua so chi chua toi da 1 so 0
            left = curr_zero + 1;
            curr_zero = right;
        }

        // Chi cap nhat khi cua so hien tai co chua it nhat mot so 0
        if (curr_zero != -1) {
            int window_len = right - left + 1;
            if (window_len > max_len) {
                max_len = window_len;
                best_zero_idx = curr_zero;
            }
        }
    }

    return best_zero_idx;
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

void runTest(int test_id, const std::vector<int>& nums, int expected_idx) {
    int res = findIndexOfZeroToReplace(nums);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: nums = ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output: " << res << "\n";
    std::cout << "  Expected: " << expected_idx << "\n";

    assert(res == expected_idx);
}

int main() {
    // Test 1: Truong hop co nhieu so 0 xen ke cac cum so 1
    std::vector<int> t1 = {0, 0, 1, 0, 1, 1, 1, 0, 1, 1};
    runTest(1, t1, 7);

    // Test 2: Mang rong va mang 1 phan tu bang 0
    std::vector<int> t2_empty;
    runTest(2, t2_empty, -1);

    std::vector<int> t3_single_zero = {0};
    runTest(3, t3_single_zero, 0);

    // Test 4: Mang toan so 1 (khong co so 0 nao de thay the)
    std::vector<int> t4 = {1, 1, 1, 1};
    runTest(4, t4, -1);

    std::cout << "All tests passed!\n";
    return 0;
}
