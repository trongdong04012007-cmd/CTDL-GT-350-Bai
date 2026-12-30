#include <iostream>
#include <vector>
#include <unordered_map>
#include <cassert>

// Tim tat ca cac mang con lien tiep cuc dai chi gom cac phan tu phan biet
std::vector<std::vector<int>> findMaximalDistinctSubarrays(const std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return result;
    }

    // Danh dau cac phan tu dang nam trong cua so [left, right - 1]
    std::unordered_map<int, bool> visited;
    int left = 0;
    int right = 0;

    while (right < n) {
        // Mo rong bien phai cho den khi gap phan tu bi trung hoac het mang
        while (right < n && !visited[nums[right]]) {
            visited[nums[right]] = true;
            ++right;
        }

        // Ghi nhan mang con cuc dai co cac phan tu phan biet
        result.push_back(std::vector<int>(nums.begin() + left, nums.begin() + right));

        // Thu hep bien trai cho den khi loai bo phan tu gay trung lap
        while (right < n && visited[nums[right]]) {
            visited[nums[left]] = false;
            ++left;
        }
    }

    return result;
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

void printNestedVector(const std::vector<std::vector<int>>& vv) {
    std::cout << "[";
    for (size_t i = 0; i < vv.size(); ++i) {
        printVector(vv[i]);
        if (i + 1 < vv.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, const std::vector<std::vector<int>>& expected) {
    std::vector<std::vector<int>> actual = findMaximalDistinctSubarrays(nums);
    std::cout << "Test " << testId << " | Input: ";
    printVector(nums);
    std::cout << " | Output: ";
    printNestedVector(actual);
    std::cout << " | Expected: ";
    printNestedVector(expected);
    std::cout << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Truong hop co ban co phan tu trung lap xen ke
    runTest(1, {5, 2, 3, 5, 4, 3}, {{5, 2, 3}, {2, 3, 5, 4}, {5, 4, 3}});

    // Test 2: Tat ca phan tu da phan biet
    runTest(2, {1, 2, 3, 4}, {{1, 2, 3, 4}});

    // Test 3: Tat ca phan tu giong nhau
    runTest(3, {4, 4, 4}, {{4}, {4}, {4}});

    // Test 4: Mang rong
    runTest(4, {}, {});

    std::cout << "All tests passed!\n";
    return 0;
}
