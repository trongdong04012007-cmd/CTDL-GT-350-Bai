#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

// Sinh tat ca cac so nhi phan tu 1 den N bang Hang doi (Queue)
std::vector<std::string> generateBinaryNumbers(int n) {
    std::vector<std::string> result;
    if (n <= 0) {
        return result;
    }

    std::queue<std::string> q;
    q.push("1");

    for (int i = 0; i < n; ++i) {
        std::string current = q.front();
        q.pop();

        result.push_back(current);

        // Tu so nhi phan hien tai, sinh ra hai so ke tiep bang cach noi '0' va '1'
        q.push(current + "0");
        q.push(current + "1");
    }

    return result;
}

std::string vectorToString(const std::vector<std::string>& vec) {
    std::string out = "[";
    for (std::size_t i = 0; i < vec.size(); ++i) {
        out += vec[i];
        if (i + 1 < vec.size()) {
            out += ", ";
        }
    }
    out += "]";
    return out;
}

void runTest(int testId, int n, const std::vector<std::string>& expected) {
    std::vector<std::string> result = generateBinaryNumbers(n);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: N = " << n << "\n";
    std::cout << "Output: " << vectorToString(result) << "\n";
    std::cout << "Expected: " << vectorToString(expected) << "\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: N = 5
    runTest(1, 5, {"1", "10", "11", "100", "101"});

    // Test 2: N = 1 (truong hop nho nhat hop le)
    runTest(2, 1, {"1"});

    // Test 3: N = 8
    runTest(3, 8, {"1", "10", "11", "100", "101", "110", "111", "1000"});

    // Test 4: Truong hop bien N = 0 va N am
    runTest(4, 0, {});
    runTest(5, -3, {});

    std::cout << "All tests passed!\n";
    return 0;
}
