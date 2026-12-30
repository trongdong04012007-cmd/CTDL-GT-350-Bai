#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Chuyen doi so nguyen duong n (1-indexed) sang ten cot Excel tuong ung.
// Neu n <= 0 thi tra ve chuoi rong.
std::string convertToExcelColumn(long long n) {
    if (n <= 0) {
        return "";
    }

    std::string result;
    while (n > 0) {
        // Giam n di 1 de dua ve he dem co so 26 bat dau tu 0 ('A' = 0 ... 'Z' = 25)
        --n;
        char ch = static_cast<char>('A' + (n % 26));
        result.push_back(ch);
        n /= 26;
    }

    // Dao nguoc chuoi vi cac ky tu duoc them tu hang don vi tro len
    std::reverse(result.begin(), result.end());
    return result;
}

struct TestCase {
    long long input;
    std::string expected;
};

int main() {
    std::vector<TestCase> tests = {
        {27, "AA"},
        {1, "A"},
        {702, "ZZ"},
        {1000, "ALL"},
        {0, ""}
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        std::string output = convertToExcelColumn(tests[i].input);
        std::cout << "Test " << (i + 1)
                  << " | Input: n = " << tests[i].input
                  << " | Output: \"" << output << "\""
                  << " | Expected: \"" << tests[i].expected << "\"\n";
        assert(output == tests[i].expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
