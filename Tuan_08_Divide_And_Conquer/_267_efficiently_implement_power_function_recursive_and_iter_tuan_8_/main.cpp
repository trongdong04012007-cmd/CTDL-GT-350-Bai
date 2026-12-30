#include <iostream>
#include <cmath>
#include <climits>
#include <cassert>

// Ham ho tro tinh x^exp theo de quy (exp >= 0)
double powerRecHelper(double x, unsigned long long exp) {
    if (exp == 0ULL) {
        return 1.0;
    }
    double half = powerRecHelper(x, exp >> 1);
    if (exp & 1ULL) {
        return half * half * x;
    }
    return half * half;
}

// Tinh x^n bang phuong phap de quy (Binary Exponentiation) - O(log |n|)
double powerRecursive(double x, long long n) {
    if (n == 0) {
        return 1.0;
    }
    unsigned long long exp = 0ULL;
    if (n < 0) {
        x = 1.0 / x;
        // Chuyen doi an toan ke ca khi n == LLONG_MIN hoac INT_MIN
        exp = static_cast<unsigned long long>(-(n + 1)) + 1ULL;
    } else {
        exp = static_cast<unsigned long long>(n);
    }
    return powerRecHelper(x, exp);
}

// Tinh x^n bang phuong phap lap (Iterative Binary Exponentiation) - O(log |n|)
double powerIterative(double x, long long n) {
    if (n == 0) {
        return 1.0;
    }
    unsigned long long exp = 0ULL;
    if (n < 0) {
        x = 1.0 / x;
        exp = static_cast<unsigned long long>(-(n + 1)) + 1ULL;
    } else {
        exp = static_cast<unsigned long long>(n);
    }

    double result = 1.0;
    while (exp > 0ULL) {
        if (exp & 1ULL) {
            result *= x;
        }
        x *= x;
        exp >>= 1;
    }
    return result;
}

bool almostEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

int main() {
    // Test 1: Co so duong/am voi so mu duong
    {
        double rec1 = powerRecursive(2.0, 10);
        double iter1 = powerIterative(2.0, 10);
        std::cout << "Test 1a - Input: x = 2, n = 10 | Output: rec=" << rec1
                  << ", iter=" << iter1 << " | Expected: 1024\n";
        assert(almostEqual(rec1, 1024.0) && almostEqual(iter1, 1024.0));

        double rec2 = powerRecursive(-2.0, 3);
        double iter2 = powerIterative(-2.0, 3);
        std::cout << "Test 1b - Input: x = -2, n = 3 | Output: rec=" << rec2
                  << ", iter=" << iter2 << " | Expected: -8\n";
        assert(almostEqual(rec2, -8.0) && almostEqual(iter2, -8.0));
    }

    // Test 2: Truong hop bien (so mu = 0, co so = 0, co so = 1)
    {
        double rec0 = powerRecursive(5.0, 0);
        double iter0 = powerIterative(5.0, 0);
        std::cout << "Test 2a - Input: x = 5, n = 0 | Output: rec=" << rec0
                  << ", iter=" << iter0 << " | Expected: 1\n";
        assert(almostEqual(rec0, 1.0) && almostEqual(iter0, 1.0));

        double recZero = powerRecursive(0.0, 5);
        double iterZero = powerIterative(0.0, 5);
        std::cout << "Test 2b - Input: x = 0, n = 5 | Output: rec=" << recZero
                  << ", iter=" << iterZero << " | Expected: 0\n";
        assert(almostEqual(recZero, 0.0) && almostEqual(iterZero, 0.0));
    }

    // Test 3: So mu am va truong hop bien INT_MIN
    {
        double recNeg = powerRecursive(2.0, -3);
        double iterNeg = powerIterative(2.0, -3);
        std::cout << "Test 3a - Input: x = 2, n = -3 | Output: rec=" << recNeg
                  << ", iter=" << iterNeg << " | Expected: 0.125\n";
        assert(almostEqual(recNeg, 0.125) && almostEqual(iterNeg, 0.125));

        double recMin = powerRecursive(-1.0, static_cast<long long>(INT_MIN));
        double iterMin = powerIterative(-1.0, static_cast<long long>(INT_MIN));
        std::cout << "Test 3b - Input: x = -1, n = INT_MIN | Output: rec=" << recMin
                  << ", iter=" << iterMin << " | Expected: 1\n";
        assert(almostEqual(recMin, 1.0) && almostEqual(iterMin, 1.0));
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
