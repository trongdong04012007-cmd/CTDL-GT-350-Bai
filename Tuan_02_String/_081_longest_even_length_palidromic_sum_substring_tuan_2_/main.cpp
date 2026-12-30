#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

// Tim do dai chuoi con co do dai chan dai nhat sao cho tong nua trai bang tong nua phai
int longestEvenLengthEqualSumSubstring(const std::string& digits) {
    int n = static_cast<int>(digits.size());
    int maxLen = 0;

    // Thu tat ca cac tam giua (i, i + 1) va mo rong dan sang hai phia
    for (int i = 0; i < n - 1; ++i) {
        int left = i;
        int right = i + 1;
        int leftSum = 0;
        int rightSum = 0;

        while (left >= 0 && right < n) {
            leftSum += (digits[left] - '0');
            rightSum += (digits[right] - '0');

            if (leftSum == rightSum) {
                int currentLen = right - left + 1;
                if (currentLen > maxLen) {
                    maxLen = currentLen;
                }
            }

            --left;
            ++right;
        }
    }

    return maxLen;
}

int main() {
    // Test 1: Truong hop co ban
    {
        std::string s = "1538023";
        int expected = 4; // "5380" (5+3 == 8+0)
        int out = longestEvenLengthEqualSumSubstring(s);
        std::cout << "Test 1\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    // Test 2: Toan bo chuoi thoa man
    {
        std::string s = "123123";
        int expected = 6; // "123123" (1+2+3 == 1+2+3)
        int out = longestEvenLengthEqualSumSubstring(s);
        std::cout << "Test 2\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien - chuoi rong, 1 ky tu, va khong co chuoi con thoa man
    {
        std::string s1 = "";
        std::string s2 = "9";
        std::string s3 = "1234";
        int out1 = longestEvenLengthEqualSumSubstring(s1);
        int out2 = longestEvenLengthEqualSumSubstring(s2);
        int out3 = longestEvenLengthEqualSumSubstring(s3);
        std::cout << "Test 3\nInput: \"\", \"9\", \"1234\"\nOutput: " << out1 << ", " << out2
                  << ", " << out3 << "\nExpected: 0, 0, 0\n\n";
        assert(out1 == 0);
        assert(out2 == 0);
        assert(out3 == 0);
    }

    // Test 4: Truong hop toan chu so trung lap ("0000")
    {
        std::string s = "0000";
        int expected = 4;
        int out = longestEvenLengthEqualSumSubstring(s);
        std::cout << "Test 4\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
