#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Tim duong di co tong lon nhat tren hai mang da sap xep tang dan X va Y.
// Co the chuyen doi giua hai mang tai cac phan tu co gia tri bang nhau.
// Su dung ky thuat hai con tro (Two Pointers) voi do phuc tap O(m + n).
long long findMaxSumPath(const std::vector<int>& X, const std::vector<int>& Y) {
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());

    int i = 0;
    int j = 0;
    long long sumX = 0;
    long long sumY = 0;
    long long maxSum = 0;

    while (i < m && j < n) {
        if (X[i] < Y[j]) {
            sumX += X[i];
            ++i;
        } else if (Y[j] < X[i]) {
            sumY += Y[j];
            ++j;
        } else {
            // Tai giao diem X[i] == Y[j], chon nhanh co tong lon hon truoc do va cong nut chung
            maxSum += std::max(sumX, sumY) + X[i];
            sumX = 0;
            sumY = 0;
            ++i;
            ++j;
        }
    }

    // Cong don cac phan tu con lai cua mang X (neu con)
    while (i < m) {
        sumX += X[i];
        ++i;
    }

    // Cong don cac phan tu con lai cua mang Y (neu con)
    while (j < n) {
        sumY += Y[j];
        ++j;
    }

    // Chon nhanh cuoi cung co tong lon hon
    maxSum += std::max(sumX, sumY);
    return maxSum;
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

static void runTest(int testId, const std::vector<int>& X, const std::vector<int>& Y,
                    long long expected) {
    long long actual = findMaxSumPath(X, Y);
    std::cout << "Test " << testId << ": X = ";
    printArray(X);
    std::cout << ", Y = ";
    printArray(Y);
    std::cout << "\n";
    std::cout << "  Output   : " << actual << "\n";
    std::cout << "  Expected : " << expected << "\n";

    assert(actual == expected);
}

int main() {
    // Test 1: Truong hop co ban co nhieu giao diem
    std::vector<int> x1 = {3, 6, 7, 8, 10, 12, 15, 18, 100};
    std::vector<int> y1 = {1, 2, 3, 5, 7, 9, 10, 11, 15, 16, 18, 25, 50};
    runTest(1, x1, y1, 199);

    // Test 2: Hai mang khong co phan tu chung nao
    std::vector<int> x2 = {1, 5, 10};
    std::vector<int> y2 = {2, 3, 4};
    runTest(2, x2, y2, 16);

    // Test 3: Hai mang co phan tu am va phan tu chung am
    std::vector<int> x3 = {-5, -1, 4};
    std::vector<int> y3 = {-2, -1, 3};
    runTest(3, x3, y3, 1);

    // Test 4: Truong hop bien - mot mang rong
    std::vector<int> x4;
    std::vector<int> y4 = {1, 2, 3};
    runTest(4, x4, y4, 6);

    std::cout << "All tests passed!\n";
    return 0;
}
