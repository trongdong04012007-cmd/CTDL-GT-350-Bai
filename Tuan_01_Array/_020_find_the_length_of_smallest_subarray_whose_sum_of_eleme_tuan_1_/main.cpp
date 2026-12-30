#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <iostream>
#include <vector>

// Tim do dai nho nhat cua mang con lien tiep co tong phan tu lon hon han target (> target)
// Su dung Tong tien to (Prefix Sum) ket hop Hang doi hai dau don dieu (Monotonic Deque)
// Hoat dong trong O(n) cho ca mang so duong lan mang co so am
int findSmallestSubarrayLength(const std::vector<int>& nums, long long target) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return 0;
    }

    // Xay dung mang tong tien to: prefix[i] la tong cua i phan tu dau tien
    std::vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefix[i + 1] = prefix[i] + nums[i];
    }

    int minLen = INT_MAX;
    // Deque luu cac chi so j sao cho prefix[j] tang nghiem ngat
    std::deque<int> dq;

    for (int i = 0; i <= n; ++i) {
        // Neu prefix[i] - prefix[dq.front()] > target thi [dq.front(), i - 1] thoa man
        // Co the loai bo dq.front() vi cac chi so i sau nay chi tao ra doan dai hon
        while (!dq.empty() && prefix[i] - prefix[dq.front()] > target) {
            minLen = std::min(minLen, i - dq.front());
            dq.pop_front();
        }

        // Giu tinh don dieu tang cua prefix trong deque
        // Neu prefix[i] <= prefix[dq.back()] thi i luon tot hon dq.back() cho moi vi tri sau
        while (!dq.empty() && prefix[i] <= prefix[dq.back()]) {
            dq.pop_back();
        }

        dq.push_back(i);
    }

    return (minLen == INT_MAX) ? 0 : minLen;
}

static void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

static void runTest(int testId, const std::vector<int>& nums, long long target, int expected) {
    int actual = findSmallestSubarrayLength(nums, target);
    std::cout << "Test " << testId << ": Input = ";
    printArray(nums);
    std::cout << ", target = " << target << "\n";
    std::cout << "  Output   : " << actual << "\n";
    std::cout << "  Expected : " << expected << "\n";

    assert(actual == expected);
}

int main() {
    // Test 1: Truong hop co ban voi mang so duong
    std::vector<int> a1 = {1, 2, 3, 4, 5, 6, 7, 8};
    runTest(1, a1, 20, 3); // [6, 7, 8] co tong 21 > 20

    // Test 2: Phan tu don le da lon hon target
    std::vector<int> a2 = {1, 2, 3, 4, 5, 6, 7, 8};
    runTest(2, a2, 7, 1); // [8] co tong 8 > 7

    // Test 3: Mang co so am
    std::vector<int> a3 = {2, -1, 3};
    runTest(3, a3, 2, 1); // [3] co tong 3 > 2

    // Test 4: Khong co mang con nao co tong > target
    std::vector<int> a4 = {1, 2, 3, 4};
    runTest(4, a4, 10, 0);

    // Test 5: Truong hop bien - mang rong
    std::vector<int> a5;
    runTest(5, a5, 5, 0);

    std::cout << "All tests passed!\n";
    return 0;
}
