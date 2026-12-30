#include <cassert>
#include <iostream>
#include <unordered_set>
#include <vector>

// Kiem tra xem mang co ton tai mang con lien tiep co tong bang 0 hay khong
bool hasZeroSumSubarray(const std::vector<int>& nums) {
    // Luu cac gia tri tong tien to (prefix sum) da gap; dung long long de tranh tran so
    std::unordered_set<long long> seenPrefixSums;
    // Chen 0 vao tap hop de xu ly truong hop tong tien to tu chi so 0 den i bang 0
    seenPrefixSums.insert(0LL);

    long long prefixSum = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        prefixSum += nums[i];

        // Neu prefixSum da tung xuat hien, doan con o giua co tong bang 0
        if (seenPrefixSums.find(prefixSum) != seenPrefixSums.end()) {
            return true;
        }
        seenPrefixSums.insert(prefixSum);
    }

    return false;
}

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << nums[i];
        if (i + 1 < nums.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, bool expected) {
    bool actual = hasZeroSumSubarray(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "  Output  : " << (actual ? "true" : "false") << "\n";
    std::cout << "  Expected: " << (expected ? "true" : "false") << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Truong hop co ban co nhieu mang con tong bang 0
    std::vector<int> t1;
    t1.push_back(3);
    t1.push_back(4);
    t1.push_back(-7);
    t1.push_back(3);
    t1.push_back(1);
    t1.push_back(3);
    t1.push_back(1);
    t1.push_back(-4);
    t1.push_back(-2);
    t1.push_back(-2);
    runTest(1, t1, true);

    // Test 2: Mang rong (truong hop bien)
    std::vector<int> t2;
    runTest(2, t2, false);

    // Test 3: Mang 1 phan tu bang 0 va mang 1 phan tu khac 0
    std::vector<int> t3;
    t3.push_back(0);
    runTest(3, t3, true);

    // Test 4: Mang khong co mang con nao tong bang 0 (tat ca so duong)
    std::vector<int> t4;
    t4.push_back(1);
    t4.push_back(2);
    t4.push_back(3);
    t4.push_back(4);
    runTest(4, t4, false);

    // Test 5: Mang co so am va mang con nam o giua mang
    std::vector<int> t5;
    t5.push_back(4);
    t5.push_back(2);
    t5.push_back(-3);
    t5.push_back(1);
    t5.push_back(6);
    runTest(5, t5, true);

    std::cout << "All tests passed!\n";
    return 0;
}
