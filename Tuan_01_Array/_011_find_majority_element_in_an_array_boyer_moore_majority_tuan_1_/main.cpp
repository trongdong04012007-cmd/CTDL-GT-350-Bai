#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Thuat toan Boyer-Moore Majority Vote tim phan tu chiem da so (> n/2 lan)
// Tra ve pair<bool, int>: (tim thay hay khong, gia tri phan tu da so)
std::pair<bool, int> findMajorityElement(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return std::make_pair(false, 0);
    }

    // Pha 1: Tim ung vien tiem nang bang co che bo phieu loai tru
    int candidate = 0;
    int votes = 0;
    for (int i = 0; i < n; ++i) {
        if (votes == 0) {
            candidate = nums[i];
            votes = 1;
        } else if (nums[i] == candidate) {
            ++votes;
        } else {
            --votes;
        }
    }

    // Pha 2: Kiem tra lai tan suat xuat hien cua ung vien co thuc su > n/2
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (nums[i] == candidate) {
            ++count;
        }
    }

    if (count > n / 2) {
        return std::make_pair(true, candidate);
    }
    return std::make_pair(false, 0);
}

void printVector(const std::vector<int>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, bool expectedFound, int expectedVal) {
    std::pair<bool, int> result = findMajorityElement(nums);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    if (result.first) {
        std::cout << "Found (" << result.second << ")";
    } else {
        std::cout << "Not found";
    }
    std::cout << "\n";
    std::cout << "  Expected: ";
    if (expectedFound) {
        std::cout << "Found (" << expectedVal << ")";
    } else {
        std::cout << "Not found";
    }
    std::cout << "\n\n";

    assert(result.first == expectedFound);
    if (expectedFound) {
        assert(result.second == expectedVal);
    }
}

int main() {
    // Test 1: Truong hop co ban co phan tu da so
    runTest(1, std::vector<int>{2, 8, 7, 2, 2, 5, 2, 3, 1, 2, 2}, true, 2);

    // Test 2: Khong co phan tu nao xuat hien > n/2 lan (ke ca hoa n/2)
    runTest(2, std::vector<int>{1, 2, 1, 2}, false, 0);

    // Test 3: Truong hop bien - mang 1 phan tu va mang rong
    runTest(3, std::vector<int>{42}, true, 42);
    runTest(4, std::vector<int>{}, false, 0);

    // Test 5: Mang chua so am
    runTest(5, std::vector<int>{-1, -1, 3, -1, 4, -1}, true, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
