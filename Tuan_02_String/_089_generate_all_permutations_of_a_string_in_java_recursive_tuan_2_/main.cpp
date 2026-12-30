#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui sinh tat ca hoan vi duy nhat theo thu tu tu dien
void backtrackPermute(const std::string& sortedStr, std::vector<bool>& used,
                      std::string& current, std::vector<std::string>& result) {
    if (current.size() == sortedStr.size()) {
        result.push_back(current);
        return;
    }
    for (size_t i = 0; i < sortedStr.size(); ++i) {
        if (used[i]) {
            continue;
        }
        // Bo qua ky tu trung lap o cung muc de quy de tranh sinh hoan vi trung
        if (i > 0 && sortedStr[i] == sortedStr[i - 1] && !used[i - 1]) {
            continue;
        }
        used[i] = true;
        current.push_back(sortedStr[i]);
        backtrackPermute(sortedStr, used, current, result);
        current.pop_back();
        used[i] = false;
    }
}

// Cach 1: De quy (Recursive)
std::vector<std::string> generatePermutationsRecursive(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }
    std::sort(s.begin(), s.end());
    std::vector<bool> used(s.size(), false);
    std::string current;
    current.reserve(s.size());
    backtrackPermute(s, used, current, result);
    return result;
}

// Ham ho tro tim hoan vi ke tiep theo thu tu tu dien (thuat toan Narayana Pandita)
bool nextLexPermutation(std::string& s) {
    int n = static_cast<int>(s.size());
    int i = n - 2;
    // Buoc 1: Tim vi tri i lon nhat sao cho s[i] < s[i + 1]
    while (i >= 0 && s[i] >= s[i + 1]) {
        --i;
    }
    if (i < 0) {
        return false;
    }
    // Buoc 2: Tim vi tri j lon nhat > i sao cho s[j] > s[i]
    int j = n - 1;
    while (s[j] <= s[i]) {
        --j;
    }
    // Buoc 3: Hoan doi s[i] va s[j], sau do dao nguoc doan [i + 1, n - 1]
    std::swap(s[i], s[j]);
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Cach 2: Lap (Iterative)
std::vector<std::string> generatePermutationsIterative(std::string s) {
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

void runTest(int testId, const std::string& input,
             const std::vector<std::string>& expected) {
    std::vector<std::string> rec = generatePermutationsRecursive(input);
    std::vector<std::string> iter = generatePermutationsIterative(input);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : \"" << input << "\"\n";
    std::cout << "  Output  : (Rec)  " << formatVector(rec) << "\n";
    std::cout << "            (Iter) " << formatVector(iter) << "\n";
    std::cout << "  Expected: " << formatVector(expected) << "\n\n";

    assert(rec == expected);
    assert(iter == expected);
}

int main() {
    // Test 1: Chuoi gom cac ky tu phan biet
    {
        std::vector<std::string> expected;
        expected.push_back("ABC");
        expected.push_back("ACB");
        expected.push_back("BAC");
        expected.push_back("BCA");
        expected.push_back("CAB");
        expected.push_back("CBA");
        runTest(1, "ABC", expected);
    }

    // Test 2: Chuoi rong
    {
        std::vector<std::string> expected;
        runTest(2, "", expected);
    }

    // Test 3: Chuoi chi co 1 ky tu
    {
        std::vector<std::string> expected;
        expected.push_back("A");
        runTest(3, "A", expected);
    }

    // Test 4: Chuoi co ky tu trung lap
    {
        std::vector<std::string> expected;
        expected.push_back("AAB");
        expected.push_back("ABA");
        expected.push_back("BAA");
        runTest(4, "AAB", expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
