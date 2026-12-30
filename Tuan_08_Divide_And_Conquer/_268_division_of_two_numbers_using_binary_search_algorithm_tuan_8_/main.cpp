#include <iostream>
#include <cmath>
#include <iomanip>
#include <cassert>

// Chia hai so x / y khong dung toan tu '/' hay '%' bang Binary Search
bool divideBinarySearch(double x, double y, double& result) {
    // Khong the chia cho 0
    if (y == 0.0) {
        return false;
    }

    if (x == 0.0) {
        result = 0.0;
        return true;
    }

    // Xac dinh dau cua thuong
    int sign = ((x < 0.0) ^ (y < 0.0)) ? -1 : 1;
    double absX = std::fabs(x);
    double absY = std::fabs(y);

    // Tim can tren cho thuong bang cach nhan doi (khong dung phep chia)
    double low = 0.0;
    double high = 1.0;
    while (high * absY < absX) {
        high *= 2.0;
    }

    // Tim kiem nhi phan 100 buoc de dat do chinh xac toi da cua kieu double
    for (int iter = 0; iter < 100; ++iter) {
        double mid = low + (high - low) * 0.5;
        if (mid * absY <= absX) {
            low = mid;
        } else {
            high = mid;
        }
    }

    result = sign * (low + (high - low) * 0.5);
    return true;
}

bool almostEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

int main() {
    std::cout << std::fixed << std::setprecision(9);

    // Test 1: Phep chia so duong co du va chia het
    {
        double res1 = 0.0;
        bool ok1 = divideBinarySearch(22.0, 7.0, res1);
        double expected1 = 22.0 / 7.0;
        std::cout << "Test 1a - Input: 22.0 / 7.0 | Output: " << res1
                  << " | Expected: " << expected1 << "\n";
        assert(ok1 && almostEqual(res1, expected1));

        double res2 = 0.0;
        bool ok2 = divideBinarySearch(100.0, 4.0, res2);
        std::cout << "Test 1b - Input: 100.0 / 4.0 | Output: " << res2
                  << " | Expected: 25.000000000\n";
        assert(ok2 && almostEqual(res2, 25.0));
    }

    // Test 2: So am va tu so bang 0
    {
        double resNeg1 = 0.0;
        bool okNeg1 = divideBinarySearch(-22.0, 7.0, resNeg1);
        std::cout << "Test 2a - Input: -22.0 / 7.0 | Output: " << resNeg1
                  << " | Expected: " << (-22.0 / 7.0) << "\n";
        assert(okNeg1 && almostEqual(resNeg1, -22.0 / 7.0));

        double resNeg2 = 0.0;
        bool okNeg2 = divideBinarySearch(-15.0, -3.0, resNeg2);
        std::cout << "Test 2b - Input: -15.0 / -3.0 | Output: " << resNeg2
                  << " | Expected: 5.000000000\n";
        assert(okNeg2 && almostEqual(resNeg2, 5.0));

        double resZero = 0.0;
        bool okZero = divideBinarySearch(0.0, 5.0, resZero);
        std::cout << "Test 2c - Input: 0.0 / 5.0 | Output: " << resZero
                  << " | Expected: 0.000000000\n";
        assert(okZero && almostEqual(resZero, 0.0));
    }

    // Test 3: Mau so < 1, tu so < mau so, va chia cho 0
    {
        double resSmallDiv = 0.0;
        bool okSmallDiv = divideBinarySearch(10.0, 0.25, resSmallDiv);
        std::cout << "Test 3a - Input: 10.0 / 0.25 | Output: " << resSmallDiv
                  << " | Expected: 40.000000000\n";
        assert(okSmallDiv && almostEqual(resSmallDiv, 40.0));

        double resFrac = 0.0;
        bool okFrac = divideBinarySearch(1.0, 8.0, resFrac);
        std::cout << "Test 3b - Input: 1.0 / 8.0 | Output: " << resFrac
                  << " | Expected: 0.125000000\n";
        assert(okFrac && almostEqual(resFrac, 0.125));

        double resDivZero = 0.0;
        bool okDivZero = divideBinarySearch(10.0, 0.0, resDivZero);
        std::cout << "Test 3c - Input: 10.0 / 0.0 | Output: valid="
                  << (okDivZero ? "true" : "false") << " | Expected: valid=false\n";
        assert(!okDivZero);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
