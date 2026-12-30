#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// De quy sinh cac so nhi phan N chu so sao cho tong bit o nua dau bang nua sau
// diff = (tong bit 1 nua trai) - (tong bit 1 nua phai)
void generateEqualHalves(int halfLen, int pos, int diff, bool isOdd,
                         std::string& left, std::string& right,
                         std::vector<std::string>& result) {
    // Cat tia: chenh lech tuyet doi khong the bu dap bang so cap vi tri con lai
    int remaining = halfLen - pos;
    if (std::abs(diff) > remaining) {
        return;
    }

    // Khi da dien xong nua dau va nua sau
    if (pos == halfLen) {
        if (diff == 0) {
            if (isOdd) {
                result.push_back(left + "0" + right);
                result.push_back(left + "1" + right);
            } else {
                result.push_back(left + right);
            }
        }
        return;
    }

    // Thu 4 cap bit cho vi tri pos cua nua trai va nua phai
    // 1. left = '0', right = '0' -> diff khong doi
    left[pos] = '0';
    right[pos] = '0';
    generateEqualHalves(halfLen, pos + 1, diff, isOdd, left, right, result);

    // 2. left = '0', right = '1' -> diff giam 1
    left[pos] = '0';
    right[pos] = '1';
    generateEqualHalves(halfLen, pos + 1, diff - 1, isOdd, left, right, result);

    // 3. left = '1', right = '0' -> diff tang 1
    left[pos] = '1';
    right[pos] = '0';
    generateEqualHalves(halfLen, pos + 1, diff + 1, isOdd, left, right, result);

    // 4. left = '1', right = '1' -> diff khong doi
    left[pos] = '1';
    right[pos] = '1';
    generateEqualHalves(halfLen, pos + 1, diff, isOdd, left, right, result);
}

std::vector<std::string> findEqualSumHalves(int n) {
    std::vector<std::string> result;
    if (n <= 0) {
        return result;
    }

    int halfLen = n / 2;
    bool isOdd = (n % 2 != 0);
    std::string left(halfLen, '0');
    std::string right(halfLen, '0');

    generateEqualHalves(halfLen, 0, 0, isOdd, left, right, result);
    std::sort(result.begin(), result.end());
    return result;
}

void printVector(const std::vector<std::string>& v) {
    if (v.empty()) {
        std::cout << "(empty)";
        return;
    }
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
    // Test 1: N chan (N = 4)
    {
        int n = 4;
        std::vector<std::string> out = findEqualSumHalves(n);
        std::vector<std::string> expected;
        expected.push_back("0000");
        expected.push_back("0101");
        expected.push_back("0110");
        expected.push_back("1001");
        expected.push_back("1010");
        expected.push_back("1111");

        std::cout << "Test 1\nInput: N = " << n << "\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: N le (N = 3 -> bit giua co the la 0 hoac 1)
    {
        int n = 3;
        std::vector<std::string> out = findEqualSumHalves(n);
        std::vector<std::string> expected;
        expected.push_back("000");
        expected.push_back("010");
        expected.push_back("101");
        expected.push_back("111");

        std::cout << "Test 2\nInput: N = " << n << "\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien N = 1 va N = 0
    {
        std::vector<std::string> o1 = findEqualSumHalves(1);
        std::vector<std::string> o2 = findEqualSumHalves(0);
        std::vector<std::string> e1;
        e1.push_back("0");
        e1.push_back("1");
        std::vector<std::string> e2;

        std::cout << "Test 3\nInput: N = 1, N = 0\nOutput: ";
        printVector(o1);
        std::cout << ", ";
        printVector(o2);
        std::cout << "\nExpected: ";
        printVector(e1);
        std::cout << ", ";
        printVector(e2);
        std::cout << "\n\n";
        assert(o1 == e1 && o2 == e2);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
