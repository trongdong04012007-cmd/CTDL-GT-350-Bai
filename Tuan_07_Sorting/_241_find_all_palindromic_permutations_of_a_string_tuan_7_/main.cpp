#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

// Tim tat ca cac hoan vi doi xung (palindrome) phan biet cua chuoi s theo thu tu tu dien
std::vector<std::string> findPalindromicPermutations(const std::string& s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }

    // Dem tan suat tung ky tu theo thu tu tang dan
    std::map<char, int> freq;
    for (size_t i = 0; i < s.size(); ++i) {
        freq[s[i]]++;
    }

    // Kiem tra dieu kien ton tai hoan vi doi xung: toi da 1 ky tu co tan suat le
    std::string half;
    std::string mid;
    int oddCount = 0;
    for (std::map<char, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        if (it->second % 2 != 0) {
            ++oddCount;
            if (oddCount > 1) {
                return result;
            }
            mid = std::string(1, it->first);
        }
        half.append(it->second / 2, it->first);
    }

    // half da duoc sap xep tang dan; sinh tung hoan vi ke tiep cua nua dau
    do {
        std::string revHalf = half;
        std::reverse(revHalf.begin(), revHalf.end());
        result.push_back(half + mid + revHalf);
    } while (std::next_permutation(half.begin(), half.end()));

    return result;
}

std::string formatList(const std::vector<std::string>& items) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << "\"" << items[i] << "\"";
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Chuoi do dai chan tao duoc nhieu palindrome
    std::string in1 = "aabb";
    std::vector<std::string> out1 = findPalindromicPermutations(in1);
    std::vector<std::string> exp1;
    exp1.push_back("abba");
    exp1.push_back("baab");
    std::cout << "Test 1 | Input: \"" << in1 << "\""
              << " | Output: " << formatList(out1)
              << " | Expected: " << formatList(exp1) << std::endl;
    assert(out1 == exp1);

    // Test 2: Chuoi do dai le voi 1 ky tu tan suat le
    std::string in2 = "aabbc";
    std::vector<std::string> out2 = findPalindromicPermutations(in2);
    std::vector<std::string> exp2;
    exp2.push_back("abcba");
    exp2.push_back("bacab");
    std::cout << "Test 2 | Input: \"" << in2 << "\""
              << " | Output: " << formatList(out2)
              << " | Expected: " << formatList(exp2) << std::endl;
    assert(out2 == exp2);

    // Test 3: Chuoi khong the tao thanh palindrome
    std::string in3 = "abc";
    std::vector<std::string> out3 = findPalindromicPermutations(in3);
    std::vector<std::string> exp3;
    std::cout << "Test 3 | Input: \"" << in3 << "\""
              << " | Output: " << formatList(out3)
              << " | Expected: " << formatList(exp3) << std::endl;
    assert(out3 == exp3);

    // Test 4: Truong hop bien - 1 ky tu, toan ky tu giong nhau, va chuoi rong
    std::string in4a = "a";
    std::vector<std::string> out4a = findPalindromicPermutations(in4a);
    std::vector<std::string> exp4a(1, "a");
    std::cout << "Test 4a | Input: \"" << in4a << "\""
              << " | Output: " << formatList(out4a)
              << " | Expected: " << formatList(exp4a) << std::endl;
    assert(out4a == exp4a);

    std::string in4b = "aaa";
    std::vector<std::string> out4b = findPalindromicPermutations(in4b);
    std::vector<std::string> exp4b(1, "aaa");
    std::cout << "Test 4b | Input: \"" << in4b << "\""
              << " | Output: " << formatList(out4b)
              << " | Expected: " << formatList(exp4b) << std::endl;
    assert(out4b == exp4b);

    std::string in4c = "";
    std::vector<std::string> out4c = findPalindromicPermutations(in4c);
    std::vector<std::string> exp4c;
    std::cout << "Test 4c | Input: \"" << in4c << "\""
              << " | Output: " << formatList(out4c)
              << " | Expected: " << formatList(exp4c) << std::endl;
    assert(out4c == exp4c);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
