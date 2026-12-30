#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

// Giai ma mang goc A (kich thuoc n >= 3) tu mang tong cap inp (kich thuoc m = n*(n-1)/2)
// Quy uoc ma hoa: inp chua lan luot A[i] + A[j] voi moi 0 <= i < j < n
// Tra ve mang rong neu inp khong hop le hoac khong xac dinh duy nhat
std::vector<int> decodeArray(const std::vector<int>& inp) {
    long long m = static_cast<long long>(inp.size());
    if (m < 3) {
        return {};
    }

    // Giai phuong trinh n*(n - 1) = 2*m => n = (1 + sqrt(1 + 8*m)) / 2
    long long disc = 1 + 8 * m;
    long long sq = static_cast<long long>(std::sqrt(static_cast<double>(disc)) + 0.5);
    if (sq * sq != disc || (1 + sq) % 2 != 0) {
        return {};
    }

    int n = static_cast<int>((1 + sq) / 2);
    if (n < 3) {
        return {};
    }

    // Ta co:
    //   inp[0]     = A[0] + A[1]
    //   inp[1]     = A[0] + A[2]
    //   inp[n - 1] = A[1] + A[2]
    // => 2 * A[0] = inp[0] + inp[1] - inp[n - 1]
    long long twoA0 = static_cast<long long>(inp[0]) + inp[1] - inp[n - 1];
    if (twoA0 % 2 != 0) {
        return {};
    }

    std::vector<int> result(n);
    result[0] = static_cast<int>(twoA0 / 2);

    // Tu A[0], tinh truc tiep A[1..n-1] dua vao n - 1 phan tu dau cua inp
    for (int i = 1; i < n; ++i) {
        result[i] = inp[i - 1] - result[0];
    }

    // Kiem tra lai toan bo cac cap trong inp de dam bao du lieu nhat quan
    size_t idx = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (result[i] + result[j] != inp[idx]) {
                return {};
            }
            ++idx;
        }
    }

    return result;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId,
             const std::vector<int>& encoded,
             const std::vector<int>& expected) {
    std::vector<int> output = decodeArray(encoded);
    std::cout << "Test " << testId << " | Encoded: ";
    printArray(encoded);
    std::cout << " | Output: ";
    printArray(output);
    std::cout << " | Expected: ";
    printArray(expected);
    std::cout << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Mang ma hoa 10 phan tu tu mang goc 5 phan tu {3, 4, 5, 6, 5}
    runTest(1, {7, 8, 9, 8, 9, 10, 9, 11, 10, 11}, {3, 4, 5, 6, 5});

    // Test 2: Truong hop nho nhat xac dinh duy nhat (n = 3, m = 3)
    runTest(2, {3, 4, 5}, {1, 2, 3});

    // Test 3: Mang goc co so am va so 0
    runTest(3, {-3, -5, -8, 2, -1, -3}, {-5, 2, 0, -3});

    // Test 4: Truong hop bien / khong hop le (rong, kich thuoc m khong khop, khong nguyen, tong khong nhat quan)
    runTest(4, {}, {});
    runTest(5, {3, 4}, {});
    runTest(6, {3, 4, 6}, {});
    runTest(7, {-3, -5, -8, 2, -1, 99}, {});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
