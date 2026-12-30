#include <cassert>
#include <iostream>
#include <vector>

// Thay the moi phan tu bang tich cac phan tu con lai ma khong dung phep chia (/)
// Su dung mang ket qua luu tich tien to (trai) ket hop bien tich hau to (phai)
void replaceWithProductExceptSelf(std::vector<long long>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return;
    }

    std::vector<long long> result(n, 1LL);

    // Buoc 1: result[i] luu tich tat ca phan tu ben trai vi tri i
    long long leftProduct = 1LL;
    for (int i = 0; i < n; ++i) {
        result[i] = leftProduct;
        leftProduct *= nums[i];
    }

    // Buoc 2: Nhan them tich tat ca phan tu ben phai vi tri i
    long long rightProduct = 1LL;
    for (int i = n - 1; i >= 0; --i) {
        result[i] *= rightProduct;
        rightProduct *= nums[i];
    }

    // Cap nhat lai mang ban dau
    nums = result;
}

void printVector(const std::vector<long long>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, std::vector<long long> nums, const std::vector<long long>& expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";

    replaceWithProductExceptSelf(nums);

    std::cout << "  Output  : ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printVector(expected);
    std::cout << "\n\n";

    assert(nums == expected);
}

int main() {
    // Test 1: Mang so duong co ban
    runTest(1, std::vector<long long>{1, 2, 3, 4, 5},
               std::vector<long long>{120, 60, 40, 30, 24});

    // Test 2: Mang chua mot so 0 va so am
    runTest(2, std::vector<long long>{-1, 2, 0, -3, 4},
               std::vector<long long>{0, 0, 24, 0, 0});

    // Test 3: Mang chua tu hai so 0 tro len
    runTest(3, std::vector<long long>{0, 2, 0, 4},
               std::vector<long long>{0, 0, 0, 0});

    // Test 4: Truong hop bien - mang 1 phan tu va mang rong
    runTest(4, std::vector<long long>{7},
               std::vector<long long>{1});
    runTest(5, std::vector<long long>{},
               std::vector<long long>{});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
