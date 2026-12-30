#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Tim hoan vi ke tiep theo thu tu tu dien (cai dat thu cong thuat toan next_permutation)
bool nextLexPermutation(std::string& s) {
    int n = (int)s.size();
    if (n <= 1) {
        return false;
    }

    // Buoc 1: Tim vi tri i lon nhat sao cho s[i] < s[i + 1]
    int i = n - 2;
    while (i >= 0 && s[i] >= s[i + 1]) {
        --i;
    }
    if (i < 0) {
        return false; // Da la hoan vi lon nhat theo thu tu tu dien
    }

    // Buoc 2: Tim vi tri j lon nhat (j > i) sao cho s[j] > s[i]
    int j = n - 1;
    while (s[j] <= s[i]) {
        --j;
    }

    // Buoc 3: Hoan doi s[i] va s[j], sau do dao nguoc doan s[i + 1 .. n - 1]
    std::swap(s[i], s[j]);
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Sap xep chuoi tang dan va liet ke tat ca hoan vi phan biet theo thu tu tu dien
std::vector<std::string> findAllLexPermutations(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }

    std::sort(s.begin(), s.end());
    do {
        result.push_back(s);
    } while (nextLexPermutation(s));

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
    // Test 1: Chuoi chua sap xep co cac ky tu phan biet
    std::string in1 = "CBA";
    std::vector<std::string> out1 = findAllLexPermutations(in1);
    std::vector<std::string> exp1;
    exp1.push_back("ABC");
    exp1.push_back("ACB");
    exp1.push_back("BAC");
    exp1.push_back("BCA");
    exp1.push_back("CAB");
    exp1.push_back("CBA");
    std::cout << "Test 1 | Input: \"" << in1 << "\""
              << " | Output: " << formatList(out1)
              << " | Expected: " << formatList(exp1) << std::endl;
    assert(out1 == exp1);

    // Test 2: Chuoi co ky tu trung lap (khong sinh hoan vi trung)
    std::string in2 = "ABA";
    std::vector<std::string> out2 = findAllLexPermutations(in2);
    std::vector<std::string> exp2;
    exp2.push_back("AAB");
    exp2.push_back("ABA");
    exp2.push_back("BAA");
    std::cout << "Test 2 | Input: \"" << in2 << "\""
              << " | Output: " << formatList(out2)
              << " | Expected: " << formatList(exp2) << std::endl;
    assert(out2 == exp2);

    // Test 3: Truong hop bien - 1 ky tu va chuoi rong
    std::string in3a = "X";
    std::vector<std::string> out3a = findAllLexPermutations(in3a);
    std::vector<std::string> exp3a(1, "X");
    std::cout << "Test 3a | Input: \"" << in3a << "\""
              << " | Output: " << formatList(out3a)
              << " | Expected: " << formatList(exp3a) << std::endl;
    assert(out3a == exp3a);

    std::string in3b = "";
    std::vector<std::string> out3b = findAllLexPermutations(in3b);
    std::vector<std::string> exp3b;
    std::cout << "Test 3b | Input: \"" << in3b << "\""
              << " | Output: " << formatList(out3b)
              << " | Expected: " << formatList(exp3b) << std::endl;
    assert(out3b == exp3b);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
