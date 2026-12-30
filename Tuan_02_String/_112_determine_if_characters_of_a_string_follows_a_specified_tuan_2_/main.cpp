#include <cassert>
#include <iostream>
#include <string>

// Kiem tra xem cac ky tu trong str co tuan theo dung thu tu duoc chi dinh boi pattern hay khong.
// Gia su cac ky tu trong pattern la phan biet.
bool checkPatternOrder(const std::string& str, const std::string& pattern) {
    int order[256];
    for (int i = 0; i < 256; ++i) {
        order[i] = -1;
    }

    // Gan thu tu xuat hien cho tung ky tu trong pattern
    for (int i = 0; i < (int)pattern.length(); ++i) {
        order[(unsigned char)pattern[i]] = i;
    }

    int lastOrder = -1;
    for (int i = 0; i < (int)str.length(); ++i) {
        int curOrder = order[(unsigned char)str[i]];
        if (curOrder != -1) {
            // Neu ky tu thuoc pattern nhung co thu tu nho hon ky tu truoc do -> sai thu tu
            if (curOrder < lastOrder) {
                return false;
            }
            lastOrder = curOrder;
        }
    }
    return true;
}

void runTest(int testId,
             const std::string& str,
             const std::string& pattern,
             bool expected) {
    bool output = checkPatternOrder(str, pattern);
    std::cout << "Test " << testId
              << " | Input: (\"" << str << "\", \"" << pattern << "\")"
              << " | Output: " << (output ? "true" : "false")
              << " | Expected: " << (expected ? "true" : "false")
              << std::endl;
    assert(output == expected);
}

int main() {
    runTest(1, "Techie Delight", "el", true);
    runTest(2, "Techie Delight", "ei", false);
    runTest(3, "engineers rock", "gsr", false);
    runTest(4, "engineers rock", "erk", true);
    runTest(5, "hello world", "", true);
    runTest(6, "", "abc", true);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
