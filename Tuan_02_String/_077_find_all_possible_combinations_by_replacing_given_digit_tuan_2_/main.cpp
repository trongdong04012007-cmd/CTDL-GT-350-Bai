#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// Ham de quy quay lui sinh tat ca to hop hop le
// Neu mot chu so xuat hien nhieu lan, no phai duoc thay bang cung mot ky tu
void generateCombinationsHelper(const std::vector<std::string>& lists,
                                const std::vector<int>& digits,
                                size_t idx,
                                std::string& current,
                                std::unordered_map<int, char>& chosenMap,
                                std::vector<std::string>& results) {
    if (idx == digits.size()) {
        results.push_back(current);
        return;
    }

    int d = digits[idx];
    if (d < 0 || d >= static_cast<int>(lists.size())) {
        return;
    }

    // Neu chu so d da duoc anh xa truoc do, bat buoc dung lai ky tu cu
    std::unordered_map<int, char>::const_iterator it = chosenMap.find(d);
    if (it != chosenMap.end()) {
        current.push_back(it->second);
        generateCombinationsHelper(lists, digits, idx + 1, current, chosenMap, results);
        current.pop_back();
        return;
    }

    // Thu tung ky tu trong danh sach tuong ung voi chu so d
    const std::string& chars = lists[d];
    for (size_t i = 0; i < chars.size(); ++i) {
        char ch = chars[i];
        chosenMap[d] = ch;
        current.push_back(ch);

        generateCombinationsHelper(lists, digits, idx + 1, current, chosenMap, results);

        current.pop_back();
        chosenMap.erase(d);
    }
}

std::vector<std::string> findAllCombinations(const std::vector<std::string>& lists,
                                             const std::vector<int>& digits) {
    std::vector<std::string> results;
    if (digits.empty()) {
        return results;
    }

    // Kiem tra tinh hop le cua tat ca chu so dau vao
    for (size_t i = 0; i < digits.size(); ++i) {
        if (digits[i] < 0 || digits[i] >= static_cast<int>(lists.size()) ||
            lists[digits[i]].empty()) {
            return results;
        }
    }

    std::string current;
    current.reserve(digits.size());
    std::unordered_map<int, char> chosenMap;
    generateCombinationsHelper(lists, digits, 0, current, chosenMap, results);
    return results;
}

void printVector(const std::vector<std::string>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << v[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban co chu so lap lai (0, 1, 0)
    {
        std::vector<std::string> lists;
        lists.push_back("AB");
        lists.push_back("CD");
        std::vector<int> digits;
        digits.push_back(0);
        digits.push_back(1);
        digits.push_back(0);

        std::vector<std::string> expected;
        expected.push_back("ACA");
        expected.push_back("ADA");
        expected.push_back("BCB");
        expected.push_back("BDB");

        std::vector<std::string> out = findAllCombinations(lists, digits);
        std::cout << "Test 1\nInput: digits = [0, 1, 0], lists = [\"AB\", \"CD\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien - mang digits rong
    {
        std::vector<std::string> lists;
        lists.push_back("XYZ");
        std::vector<int> digits;
        std::vector<std::string> expected;

        std::vector<std::string> out = findAllCombinations(lists, digits);
        std::cout << "Test 2\nInput: digits = [], lists = [\"XYZ\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop chi co 1 chu so va khong lap lai
    {
        std::vector<std::string> lists;
        lists.push_back("A");
        lists.push_back("PQ");
        std::vector<int> digits;
        digits.push_back(1);

        std::vector<std::string> expected;
        expected.push_back("P");
        expected.push_back("Q");

        std::vector<std::string> out = findAllCombinations(lists, digits);
        std::cout << "Test 3\nInput: digits = [1], lists = [\"A\", \"PQ\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 4: Truong hop chu so khong hop le (am hoac vuot qua gioi han)
    {
        std::vector<std::string> lists;
        lists.push_back("AB");
        std::vector<int> digits;
        digits.push_back(0);
        digits.push_back(-1);
        std::vector<std::string> expected;

        std::vector<std::string> out = findAllCombinations(lists, digits);
        std::cout << "Test 4\nInput: digits = [0, -1], lists = [\"AB\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
