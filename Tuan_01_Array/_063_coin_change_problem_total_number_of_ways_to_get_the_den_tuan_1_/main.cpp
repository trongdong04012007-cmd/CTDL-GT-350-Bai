#include <cassert>
#include <iostream>
#include <vector>

// Dem tong so cach doi tien de tao thanh gia tri target tu tap menh gia coins
// Moi loai dong xu co the dung so lan tuy y, khong phan biet thu tu (to hop)
long long countCoinChangeWays(const std::vector<int>& coins, int target) {
    if (target < 0) {
        return 0;
    }
    if (target == 0) {
        return 1;
    }

    // dp[x] = so cach tao tong x
    std::vector<long long> dp(static_cast<size_t>(target) + 1, 0);
    dp[0] = 1;

    // Duyet tung menh gia truoc de tranh dem trung cac hoan vi khac thu tu
    for (size_t i = 0; i < coins.size(); ++i) {
        int coin = coins[i];
        if (coin <= 0) {
            continue;
        }
        for (int amount = coin; amount <= target; ++amount) {
            dp[amount] += dp[amount - coin];
        }
    }

    return dp[target];
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban S = {1, 2, 3}, target = 4
    // Cac cach: {1,1,1,1}, {1,1,2}, {2,2}, {1,3} -> 4 cach
    {
        std::vector<int> coins = {1, 2, 3};
        int target = 4;
        long long output = countCoinChangeWays(coins, target);
        long long expected = 4;

        std::cout << "Test 1:\n";
        std::cout << "  Input:    coins = ";
        printVector(coins);
        std::cout << ", target = " << target << "\n";
        std::cout << "  Output:   " << output << "\n";
        std::cout << "  Expected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 2: S = {1, 3, 5, 7}, target = 8
    // Cac cach: {1x8}, {1x5,3}, {1x3,5}, {1,7}, {1x2,3x2}, {3,5} -> 6 cach
    {
        std::vector<int> coins = {1, 3, 5, 7};
        int target = 8;
        long long output = countCoinChangeWays(coins, target);
        long long expected = 6;

        std::cout << "Test 2:\n";
        std::cout << "  Input:    coins = ";
        printVector(coins);
        std::cout << ", target = " << target << "\n";
        std::cout << "  Output:   " << output << "\n";
        std::cout << "  Expected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 3: Truong hop bien (target = 0, khong the doi duoc, mang rong)
    {
        std::vector<int> coins1 = {2, 4, 6};
        long long outImpossible = countCoinChangeWays(coins1, 5); // 0 cach
        long long outZeroTarget = countCoinChangeWays(coins1, 0); // 1 cach (khong chon dong nao)

        std::vector<int> emptyCoins;
        long long outEmptyCoins = countCoinChangeWays(emptyCoins, 5); // 0 cach

        std::cout << "Test 3:\n";
        std::cout << "  Input:    ([2,4,6], 5), ([2,4,6], 0), ([], 5)\n";
        std::cout << "  Output:   " << outImpossible << ", " << outZeroTarget
                  << ", " << outEmptyCoins << "\n";
        std::cout << "  Expected: 0, 1, 0\n\n";

        assert(outImpossible == 0);
        assert(outZeroTarget == 1);
        assert(outEmptyCoins == 0);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
