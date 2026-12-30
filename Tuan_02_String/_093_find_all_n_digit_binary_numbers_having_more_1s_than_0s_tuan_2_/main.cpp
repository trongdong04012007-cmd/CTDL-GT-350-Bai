#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui sinh cac chuoi nhi phan N bit thoa man ones >= zeros o moi tien to
void backtrackBinary(int n, int ones, int zeros, std::string& current,
                     std::vector<std::string>& result) {
    if (static_cast<int>(current.size()) == n) {
        result.push_back(current);
        return;
    }

    // Luon co the them bit '1'
    current.push_back('1');
    backtrackBinary(n, ones + 1, zeros, current, result);
    current.pop_back();

    // Chi duoc them bit '0' khi so bit '1' hien tai lon hon so bit '0' (de sau khi them van co ones >= zeros)
    if (ones > zeros) {
        current.push_back('0');
        backtrackBinary(n, ones, zeros + 1, current, result);
        current.pop_back();
    }
}

std::vector<std::string> generateBinaryMoreOnesThanZeros(int n) {
    std::vector<std::string> result;
    if (n <= 0) {
        return result;
    }
    std::string current;
    current.reserve(static_cast<size_t>(n));
    backtrackBinary(n, 0, 0, current, result);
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
    std::vector<std::string> output = generateBinaryMoreOnesThanZeros(n);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : N = " << n << "\n";
    std::cout << "  Output  : " << formatVector(output) << "\n";
    std::cout << "  Expected: " << formatVector(expected) << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: N = 4
    {
        std::vector<std::string> expected;
        expected.push_back("1111");
        expected.push_back("1110");
        expected.push_back("1101");
        expected.push_back("1100");
        expected.push_back("1011");
        expected.push_back("1010");
        runTest(1, 4, expected);
    }

    // Test 2: N = 1
    {
        std::vector<std::string> expected;
        expected.push_back("1");
        runTest(2, 1, expected);
    }

    // Test 3: N = 3
    {
        std::vector<std::string> expected;
        expected.push_back("111");
        expected.push_back("110");
        expected.push_back("101");
        runTest(3, 3, expected);
    }

    // Test 4: Truong hop bien N = 0
    {
        std::vector<std::string> expected;
        runTest(4, 0, expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
