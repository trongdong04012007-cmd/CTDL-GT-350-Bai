#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Chuyen chuoi s thanh dang zig-zag qua k hang va ghep lan luot tung hang
std::string convertZigZag(const std::string& s, int k) {
    if (k <= 0) {
        return "";
    }
    if (k == 1 || k >= static_cast<int>(s.size())) {
        return s;
    }

    std::vector<std::string> rows(static_cast<size_t>(k));
    int curRow = 0;
    bool goingDown = false;

    for (size_t i = 0; i < s.size(); ++i) {
        rows[static_cast<size_t>(curRow)].push_back(s[i]);
        // Dao chieu di chuyen khi cham hang dau (0) hoac hang cuoi (k - 1)
        if (curRow == 0 || curRow == k - 1) {
            goingDown = !goingDown;
        }
        curRow += (goingDown ? 1 : -1);
    }

    std::string result;
    result.reserve(s.size());
    for (int r = 0; r < k; ++r) {
        result += rows[static_cast<size_t>(r)];
    }
    return result;
}

int main() {
    // Test 1: Truong hop co ban k = 3
    {
        std::string s = "THISISHIRING";
        int k = 3;
        // Hang 0: T   I   R
        // Hang 1: H S S I I G
        // Hang 2: I   H   N
        std::string expected = "TIRHSSIIGIHN";
        std::string out = convertZigZag(s, k);
        std::cout << "Test 1\nInput: s = \"" << s << "\", k = " << k << "\nOutput: \"" << out
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien - k = 1 va k >= s.size()
    {
        std::string s = "ABCDE";
        std::string out1 = convertZigZag(s, 1);
        std::string out2 = convertZigZag(s, 10);
        std::cout << "Test 2\nInput: s = \"ABCDE\", k = 1 and k = 10\nOutput: \"" << out1
                  << "\" and \"" << out2 << "\"\nExpected: \"ABCDE\" and \"ABCDE\"\n\n";
        assert(out1 == "ABCDE");
        assert(out2 == "ABCDE");
    }

    // Test 3: Truong hop dac biet - chuoi rong hoac k <= 0
    {
        std::string out1 = convertZigZag("", 3);
        std::string out2 = convertZigZag("HELLO", 0);
        std::cout << "Test 3\nInput: (\"\", 3) and (\"HELLO\", 0)\nOutput: \"" << out1
                  << "\" and \"" << out2 << "\"\nExpected: \"\" and \"\"\n\n";
        assert(out1 == "");
        assert(out2 == "");
    }

    // Test 4: Truong hop co ban k = 4
    {
        std::string s = "PAYPALISHIRING";
        int k = 4;
        std::string expected = "PINALSIGYAHRPI";
        std::string out = convertZigZag(s, k);
        std::cout << "Test 4\nInput: s = \"" << s << "\", k = " << k << "\nOutput: \"" << out
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
