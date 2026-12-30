#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

// Tim tat ca cac mang con lien tiep [start, end] co tong bang 0
std::vector<std::pair<int, int> > findAllZeroSumSubarrays(const std::vector<int>& nums) {
    std::vector<std::pair<int, int> > result;
    // Anh xa moi gia tri prefixSum sang danh sach cac chi so ket thuc da gap
    std::unordered_map<long long, std::vector<int> > prefixIndices;
    // Chi so -1 dai dien cho tong tien to bang 0 truoc khi bat dau mang
    prefixIndices[0LL].push_back(-1);

    long long prefixSum = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        prefixSum += nums[i];

        // Neu prefixSum da tung xuat hien tai cac chi so prevIdx,
        // moi doan [prevIdx + 1, i] deu co tong bang 0
        std::unordered_map<long long, std::vector<int> >::const_iterator it = prefixIndices.find(prefixSum);
        if (it != prefixIndices.end()) {
            const std::vector<int>& indices = it->second;
            for (size_t k = 0; k < indices.size(); ++k) {
                result.push_back(std::make_pair(indices[k] + 1, static_cast<int>(i)));
            }
        }

        prefixIndices[prefixSum].push_back(static_cast<int>(i));
    }

    return result;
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

void printSubarrays(const std::vector<int>& nums, const std::vector<std::pair<int, int> >& pairs) {
    std::cout << "[";
    for (size_t i = 0; i < pairs.size(); ++i) {
        int l = pairs[i].first;
        int r = pairs[i].second;
        std::cout << "(" << l << ".." << r << ":{";
        for (int idx = l; idx <= r; ++idx) {
            std::cout << nums[static_cast<size_t>(idx)];
            if (idx < r) {
                std::cout << ", ";
            }
        }
        std::cout << "})";
        if (i + 1 < pairs.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId,
             const std::vector<int>& nums,
             const std::vector<std::pair<int, int> >& expected) {
    std::vector<std::pair<int, int> > actual = findAllZeroSumSubarrays(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    printSubarrays(nums, actual);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printSubarrays(nums, expected);
    std::cout << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Mang co dien voi nhieu mang con tong bang 0 chong cheo nhau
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
    std::vector<std::pair<int, int> > e1;
    e1.push_back(std::make_pair(0, 2));
    e1.push_back(std::make_pair(1, 3));
    e1.push_back(std::make_pair(2, 5));
    e1.push_back(std::make_pair(5, 7));
    e1.push_back(std::make_pair(0, 9));
    e1.push_back(std::make_pair(3, 9));
    runTest(1, t1, e1);

    // Test 2: Mang rong (truong hop bien)
    std::vector<int> t2;
    std::vector<std::pair<int, int> > e2;
    runTest(2, t2, e2);

    // Test 3: Mang toan so 0 (trung lap gia tri)
    std::vector<int> t3;
    t3.push_back(0);
    t3.push_back(0);
    t3.push_back(0);
    std::vector<std::pair<int, int> > e3;
    e3.push_back(std::make_pair(0, 0));
    e3.push_back(std::make_pair(0, 1));
    e3.push_back(std::make_pair(1, 1));
    e3.push_back(std::make_pair(0, 2));
    e3.push_back(std::make_pair(1, 2));
    e3.push_back(std::make_pair(2, 2));
    runTest(3, t3, e3);

    // Test 4: Mang khong co mang con nao tong bang 0
    std::vector<int> t4;
    t4.push_back(1);
    t4.push_back(2);
    t4.push_back(3);
    t4.push_back(4);
    std::vector<std::pair<int, int> > e4;
    runTest(4, t4, e4);

    // Test 5: Mang hon hop so duong va so am
    std::vector<int> t5;
    t5.push_back(6);
    t5.push_back(3);
    t5.push_back(-1);
    t5.push_back(-3);
    t5.push_back(4);
    t5.push_back(-2);
    t5.push_back(2);
    t5.push_back(4);
    t5.push_back(6);
    t5.push_back(-12);
    t5.push_back(-7);
    std::vector<std::pair<int, int> > e5;
    e5.push_back(std::make_pair(2, 4));
    e5.push_back(std::make_pair(2, 6));
    e5.push_back(std::make_pair(5, 6));
    e5.push_back(std::make_pair(6, 9));
    e5.push_back(std::make_pair(0, 10));
    runTest(5, t5, e5);

    std::cout << "All tests passed!\n";
    return 0;
}
