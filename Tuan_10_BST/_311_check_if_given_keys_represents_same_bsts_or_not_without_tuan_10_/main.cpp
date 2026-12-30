#include <iostream>
#include <vector>
#include <climits>
#include <cassert>

// Ham de quy kiem tra hai mang khoa co tao thanh cung mot BST hay khong
// ma khong can dung cay BST thuc te.
bool isSameBSTUtil(const std::vector<int>& X, const std::vector<int>& Y,
                   int idx1, int idx2, long long minBound, long long maxBound) {
    int n = static_cast<int>(X.size());

    // Tim phan tu tiep theo trong X va Y nam trong khoang (minBound, maxBound)
    int j = idx1;
    while (j < n && (static_cast<long long>(X[j]) <= minBound ||
                     static_cast<long long>(X[j]) >= maxBound)) {
        ++j;
    }

    int k = idx2;
    while (k < n && (static_cast<long long>(Y[k]) <= minBound ||
                     static_cast<long long>(Y[k]) >= maxBound)) {
        ++k;
    }

    // Ca hai cay con deu rong
    if (j == n && k == n) {
        return true;
    }
    // Mot cay con rong, cay con lai khong rong -> khac nhau
    if (j == n || k == n) {
        return false;
    }
    // Gia tri goc cua cay con khac nhau -> khac nhau
    if (X[j] != Y[k]) {
        return false;
    }

    long long rootVal = static_cast<long long>(X[j]);
    // Kiem tra de quy cay con trai va cay con phai
    return isSameBSTUtil(X, Y, j + 1, k + 1, minBound, rootVal) &&
           isSameBSTUtil(X, Y, j + 1, k + 1, rootVal, maxBound);
}

bool areSameBST(const std::vector<int>& X, const std::vector<int>& Y) {
    if (X.size() != Y.size()) {
        return false;
    }
    long long minBound = static_cast<long long>(INT_MIN) - 1LL;
    long long maxBound = static_cast<long long>(INT_MAX) + 1LL;
    return isSameBSTUtil(X, Y, 0, 0, minBound, maxBound);
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Hai day khoa tao cung mot BST
    {
        std::vector<int> X = {15, 25, 20, 22, 30, 18, 10, 8, 9, 12, 6};
        std::vector<int> Y = {15, 10, 12, 8, 25, 30, 6, 20, 18, 9, 22};
        bool out = areSameBST(X, Y);
        bool expected = true;
        std::cout << "Test 1 - Input: X=";
        printVector(X);
        std::cout << ", Y=";
        printVector(Y);
        std::cout << " | Output: " << (out ? "true" : "false")
                  << " | Expected: " << (expected ? "true" : "false") << "\n";
        assert(out == expected);
    }

    // Test 2: Hai day khoa cung tap phan tu nhung tao BST khac nhau
    {
        std::vector<int> X = {10, 5, 15, 2, 7};
        std::vector<int> Y = {10, 15, 2, 5, 7};
        bool out = areSameBST(X, Y);
        bool expected = false;
        std::cout << "Test 2 - Input: X=";
        printVector(X);
        std::cout << ", Y=";
        printVector(Y);
        std::cout << " | Output: " << (out ? "true" : "false")
                  << " | Expected: " << (expected ? "true" : "false") << "\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien va so am (rong, 1 phan tu, khac kich thuoc, khoa am)
    {
        std::vector<int> e1, e2;
        bool outEmpty = areSameBST(e1, e2);
        std::cout << "Test 3a - Input: X=[], Y=[] | Output: "
                  << (outEmpty ? "true" : "false") << " | Expected: true\n";
        assert(outEmpty == true);

        std::vector<int> s1 = {-5};
        std::vector<int> s2 = {-5};
        bool outSingle = areSameBST(s1, s2);
        std::cout << "Test 3b - Input: X=[-5], Y=[-5] | Output: "
                  << (outSingle ? "true" : "false") << " | Expected: true\n";
        assert(outSingle == true);

        std::vector<int> diff1 = {1, 2};
        std::vector<int> diff2 = {1, 2, 3};
        bool outDiff = areSameBST(diff1, diff2);
        std::cout << "Test 3c - Input: X=[1, 2], Y=[1, 2, 3] | Output: "
                  << (outDiff ? "true" : "false") << " | Expected: false\n";
        assert(outDiff == false);

        std::vector<int> neg1 = {-10, -20, -5, -15, -3};
        std::vector<int> neg2 = {-10, -5, -3, -20, -15};
        bool outNeg = areSameBST(neg1, neg2);
        std::cout << "Test 3d - Input: X=";
        printVector(neg1);
        std::cout << ", Y=";
        printVector(neg2);
        std::cout << " | Output: " << (outNeg ? "true" : "false")
                  << " | Expected: true\n";
        assert(outNeg == true);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
