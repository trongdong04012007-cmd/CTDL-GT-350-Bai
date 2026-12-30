#include <cassert>
#include <iostream>
#include <string>

// Kiem tra chuoi co phai la palindrome bang hai con tro O(n) thoi gian, O(1) khong gian
bool isPalindrome(const std::string& s) {
    int low = 0;
    int high = (int)s.length() - 1;

    // So sanh doi xung hai dau cho den khi hai con tro gap nhau
    while (low < high) {
        if (s[low] != s[high]) {
            return false;
        }
        ++low;
        --high;
    }
    return true;
}

void runTest(int testId, const std::string& input, bool expected) {
    bool output = isPalindrome(input);
    std::cout << "Test " << testId
              << " | Input: \"" << input << "\""
              << " | Output: " << (output ? "true" : "false")
              << " | Expected: " << (expected ? "true" : "false")
              << std::endl;
    assert(output == expected);
}

int main() {
    runTest(1, "XYBYBYX", true);
    runTest(2, "abba", true);
    runTest(3, "XYBYBY", false);
    runTest(4, "", true);
    runTest(5, "a", true);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
