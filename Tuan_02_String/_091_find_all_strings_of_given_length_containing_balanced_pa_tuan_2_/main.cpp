#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui sinh tat ca chuoi ngoac can bang co do dai n
void backtrackBalanced(int halfLen, int openCount, int closeCount,
                       std::string& current, std::vector<std::string>& result) {
    if (openCount == halfLen && closeCount == halfLen) {
        result.push_back(current);
        return;
    }

    // Co the mo ngoac '(' neu so ngoac mo chua dat mot nua do dai
    if (openCount < halfLen) {
        current.push_back('(');
        backtrackBalanced(halfLen, openCount + 1, closeCount, current, result);
        current.pop_back();
    }

    // Chi duoc dong ngoac ')' khi so ngoac dong nho hon so ngoac mo hien tai
    if (closeCount < openCount) {
        current.push_back(')');
        backtrackBalanced(halfLen, openCount, closeCount + 1, current, result);
        current.pop_back();
    }
}

std::vector<std::string> generateBalancedParentheses(int n) {
    std::vector<std::string> result;
    // Chuoi ngoac can bang bat buoc phai co do dai chan va khong am
    if (n < 0 || n % 2 != 0) {
        return result;
    }

    std::string current;
    current.reserve(static_cast<size_t>(n));
    backtrackBalanced(n / 2, 0, 0, current, result);
    return result;
}

std::string formatVector(const std::vector<std::string>& v) {
    std::string out = "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        out += "\"" + v[i] + "\"";
    }
    out += "]";
    return out;
}

void runTest(int testId, int n, const std::vector<std::string>& expected) {
    std::vector<std::string> output = generateBalancedParentheses(n);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : n = " << n << "\n";
    std::cout << "  Output  : " << formatVector(output) << "\n";
    std::cout << "  Expected: " << formatVector(expected) << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: n = 4 (2 cap ngoac)
    {
        std::vector<std::string> expected;
        expected.push_back("(())");
        expected.push_back("()()");
        runTest(1, 4, expected);
    }

    // Test 2: n = 6 (3 cap ngoac)
    {
        std::vector<std::string> expected;
        expected.push_back("((()))");
        expected.push_back("(()())");
        expected.push_back("(())()");
        expected.push_back("()(())");
        expected.push_back("()()()");
        runTest(2, 6, expected);
    }

    // Test 3: Truong hop bien n le (khong ton tai chuoi can bang)
    {
        std::vector<std::string> expected;
        runTest(3, 3, expected);
    }

    // Test 4: Truong hop bien n = 0 (chuoi rong hop le, so Catalan C_0 = 1)
    {
        std::vector<std::string> expected;
        expected.push_back("");
        runTest(4, 0, expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
