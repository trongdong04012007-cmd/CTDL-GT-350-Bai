#include <cassert>
#include <iostream>
#include <vector>

// Tinh loi nhuan toi da khi duoc phep mua va ban co phieu nhieu lan
// (tai moi thoi diem chi giu toi da 1 co phieu, phai ban truoc khi mua lai)
// Su dung giai thuat Tham lam (Greedy) voi do phuc tap O(n)
long long findMaxProfit(const std::vector<int>& prices) {
    long long maxProfit = 0;
    int n = static_cast<int>(prices.size());

    // Cong don moi khoang tang gia lien tiep (tuong duong mua tai day cuc bo, ban tai dinh cuc bo)
    for (int i = 1; i < n; ++i) {
        if (prices[i] > prices[i - 1]) {
            maxProfit += static_cast<long long>(prices[i] - prices[i - 1]);
        }
    }

    return maxProfit;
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

static void runTest(int testId, const std::vector<int>& prices, long long expected) {
    long long actual = findMaxProfit(prices);
    std::cout << "Test " << testId << ": Input = ";
    printArray(prices);
    std::cout << "\n";
    std::cout << "  Output   : " << actual << "\n";
    std::cout << "  Expected : " << expected << "\n";

    assert(actual == expected);
}

int main() {
    // Test 1: Gia co phieu bien dong nhieu dinh va day
    std::vector<int> p1 = {1, 5, 2, 3, 7, 6, 4, 5};
    runTest(1, p1, 10); // (5-1) + (7-2) + (5-4) = 10

    // Test 2: Gia giam dan lien tuc (khong co loi nhuan)
    std::vector<int> p2 = {10, 8, 6, 5, 4, 2};
    runTest(2, p2, 0);

    // Test 3: Gia tang dan lien tuc
    std::vector<int> p3 = {1, 2, 3, 4, 5};
    runTest(3, p3, 4);

    // Test 4: Truong hop bien - chi co 1 ngay hoac mang rong
    std::vector<int> p4 = {5};
    runTest(4, p4, 0);

    std::vector<int> p5;
    runTest(5, p5, 0);

    std::cout << "All tests passed!\n";
    return 0;
}
