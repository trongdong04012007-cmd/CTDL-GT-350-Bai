#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// Tim do dai doan lien tiep dai nhat co tong bang nhau trong hai mang nhi phan
int longestSameSumSpan(const std::vector<int>& x, const std::vector<int>& y) {
    int n = static_cast<int>(std::min(x.size(), y.size()));
    if (n == 0) {
        return 0;
    }

    // Luu chi so xuat hien dau tien cua hieu tong tien to (prefixSumX - prefixSumY)
    std::unordered_map<int, int> firstSeen;
    firstSeen[0] = -1;

    int sumX = 0;
    int sumY = 0;
    int maxLen = 0;

    for (int i = 0; i < n; ++i) {
        sumX += x[i];
        sumY += y[i];
        int diff = sumX - sumY;

        std::unordered_map<int, int>::const_iterator it = firstSeen.find(diff);
        if (it != firstSeen.end()) {
            int len = i - it->second;
            if (len > maxLen) {
                maxLen = len;
            }
        } else {
            firstSeen[diff] = i;
        }
    }

    return maxLen;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban
    {
        std::vector<int> x = {0, 0, 1, 1, 1, 1};
        std::vector<int> y = {0, 1, 1, 0, 1, 0};
        int expected = 5;
        int output = longestSameSumSpan(x, y);

        std::cout << "Test 1\nInput: X = ";
        printVector(x);
        std::cout << ", Y = ";
        printVector(y);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 2: Toan bo mang tao thanh doan co tong bang nhau
    {
        std::vector<int> x = {0, 1, 0, 1};
        std::vector<int> y = {1, 0, 1, 0};
        int expected = 4;
        int output = longestSameSumSpan(x, y);

        std::cout << "Test 2\nInput: X = ";
        printVector(x);
        std::cout << ", Y = ";
        printVector(y);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 3: Truong hop bien (khong co doan con nao cung tong va mang rong)
    {
        std::vector<int> x = {1, 1, 1};
        std::vector<int> y = {0, 0, 0};
        int expected = 0;
        int output = longestSameSumSpan(x, y);

        std::cout << "Test 3\nInput: X = ";
        printVector(x);
        std::cout << ", Y = ";
        printVector(y);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);

        std::vector<int> emptyVec;
        assert(longestSameSumSpan(emptyVec, emptyVec) == 0);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
