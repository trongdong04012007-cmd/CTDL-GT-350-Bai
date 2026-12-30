#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Kiem tra hai chuoi s1 va s2 co dang cau (isomorphic) hay khong.
// Moi ky tu cua s1 phai anh xa 1-1 (song anh) toi dung mot ky tu cua s2.
bool areIsomorphic(const std::string& s1, const std::string& s2) {
    if (s1.size() != s2.size()) {
        return false;
    }

    int map1To2[256];
    int map2To1[256];
    std::fill_n(map1To2, 256, -1);
    std::fill_n(map2To1, 256, -1);

    for (size_t i = 0; i < s1.size(); ++i) {
        unsigned char c1 = static_cast<unsigned char>(s1[i]);
        unsigned char c2 = static_cast<unsigned char>(s2[i]);

        // Neu ca hai ky tu chua tung duoc anh xa thi thiet lap cap anh xa 1-1
        if (map1To2[c1] == -1 && map2To1[c2] == -1) {
            map1To2[c1] = static_cast<int>(c2);
            map2To1[c2] = static_cast<int>(c1);
        } else if (map1To2[c1] != static_cast<int>(c2) ||
                   map2To1[c2] != static_cast<int>(c1)) {
            // Vi pham tinh don anh hoac toan anh giua hai ky tu
            return false;
        }
    }

    return true;
}

struct TestCase {
    std::string s1;
    std::string s2;
    bool expected;
};

int main() {
    std::vector<TestCase> tests = {
        {"ACAB", "XCXY", true},
        {"foo", "bar", false},
        {"ab", "aa", false},
        {"", "", true},
        {"paper", "title", true}
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        bool output = areIsomorphic(tests[i].s1, tests[i].s2);
        std::cout << "Test " << (i + 1)
                  << " | Input: s1 = \"" << tests[i].s1 << "\", s2 = \"" << tests[i].s2 << "\""
                  << " | Output: " << (output ? "true" : "false")
                  << " | Expected: " << (tests[i].expected ? "true" : "false") << "\n";
        assert(output == tests[i].expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
