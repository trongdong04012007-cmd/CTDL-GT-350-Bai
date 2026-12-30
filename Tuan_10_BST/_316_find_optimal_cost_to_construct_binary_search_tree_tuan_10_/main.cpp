#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <climits>
#include <cassert>

// Tinh chi phi toi uu xay dung Optimal BST bang Quy hoach dong + Toi uu Knuth O(n^2)
long long optimalBSTCost(const std::vector<int>& keys, const std::vector<int>& freq) {
    int n = static_cast<int>(keys.size());
    assert(keys.size() == freq.size());
    if (n == 0) {
        return 0;
    }

    // Sap xep cac cap (key, freq) tang dan theo key de dam bao thu tu BST
    std::vector<std::pair<int, int> > items(n);
    for (int i = 0; i < n; ++i) {
        items[i] = std::make_pair(keys[i], freq[i]);
    }
    std::sort(items.begin(), items.end());

    // Mang tong tien to cua tan suat de tinh sum(freq[i..j]) trong O(1)
    std::vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefix[i + 1] = prefix[i] + static_cast<long long>(items[i].second);
    }

    // dp[i][j]: chi phi toi uu cho doan khoa [i..j]
    // opt[i][j]: chi so goc toi uu cho doan [i..j] (dung cho toi uu Knuth)
    std::vector<std::vector<long long> > dp(n, std::vector<long long>(n, 0));
    std::vector<std::vector<int> > opt(n, std::vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        dp[i][i] = static_cast<long long>(items[i].second);
        opt[i][i] = i;
    }

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            int leftOpt = opt[i][j - 1];
            int rightOpt = opt[i + 1][j];

            long long bestSub = LLONG_MAX;
            int bestRoot = leftOpt;

            // Thu cac goc r nam trong [opt[i][j-1], opt[i+1][j]]
            for (int r = leftOpt; r <= rightOpt; ++r) {
                long long leftCost = (r > i) ? dp[i][r - 1] : 0;
                long long rightCost = (r < j) ? dp[r + 1][j] : 0;
                long long cur = leftCost + rightCost;
                if (cur < bestSub) {
                    bestSub = cur;
                    bestRoot = r;
                }
            }

            long long weightSum = prefix[j + 1] - prefix[i];
            dp[i][j] = bestSub + weightSum;
            opt[i][j] = bestRoot;
        }
    }

    return dp[0][n - 1];
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Bai toan kinh dien 3 khoa da sap xep
    {
        std::vector<int> keys = {10, 12, 20};
        std::vector<int> freq = {34, 8, 50};
        long long out = optimalBSTCost(keys, freq);
        long long expected = 142; // 50*1 + 34*2 + 8*3
        std::cout << "Test 1 - Keys: ";
        printVec(keys);
        std::cout << ", Freq: ";
        printVec(freq);
        std::cout << " | Output: " << out << " | Expected: " << expected << "\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien (rong, 1 phan tu, va 3 khoa khac)
    {
        std::vector<int> emptyK, emptyF;
        long long outEmpty = optimalBSTCost(emptyK, emptyF);
        std::cout << "Test 2a (Empty) | Output: " << outEmpty << " | Expected: 0\n";
        assert(outEmpty == 0);

        std::vector<int> oneK = {10};
        std::vector<int> oneF = {42};
        long long outOne = optimalBSTCost(oneK, oneF);
        std::cout << "Test 2b (Single) | Output: " << outOne << " | Expected: 42\n";
        assert(outOne == 42);

        std::vector<int> k3 = {10, 20, 30};
        std::vector<int> f3 = {25, 10, 20};
        long long out3 = optimalBSTCost(k3, f3);
        long long exp3 = 95; // 25*1 + 20*2 + 10*3
        std::cout << "Test 2c - Keys: ";
        printVec(k3);
        std::cout << ", Freq: ";
        printVec(f3);
        std::cout << " | Output: " << out3 << " | Expected: " << exp3 << "\n";
        assert(out3 == exp3);
    }

    // Test 3: Dau vao chua sap xep va 4 khoa
    {
        std::vector<int> keys = {30, 10, 20, 40};
        std::vector<int> freq = {40, 10, 30, 20};
        long long out = optimalBSTCost(keys, freq);
        long long expected = 170; // Sau sap xep: (10,10), (20,30), (30,40), (40,20)
        std::cout << "Test 3 (Unsorted 4 keys) - Keys: ";
        printVec(keys);
        std::cout << ", Freq: ";
        printVec(freq);
        std::cout << " | Output: " << out << " | Expected: " << expected << "\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
