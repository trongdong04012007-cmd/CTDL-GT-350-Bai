#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui sinh tat ca cac to hop tu tu ban phim dien thoai.
void backtrackKeypad(const std::string& digits, size_t index,
                     const std::vector<std::string>& keypad,
                     std::string& current,
                     std::vector<std::string>& results) {
    if (index == digits.size()) {
        results.push_back(current);
        return;
    }

    int digit = digits[index] - '0';
    const std::string& letters = keypad[static_cast<size_t>(digit)];
    for (size_t i = 0; i < letters.size(); ++i) {
        current.push_back(letters[i]);
        backtrackKeypad(digits, index + 1, keypad, current, results);
        current.pop_back();
    }
}

// Tim tat ca cac to hop chu cai tao thanh tu chuoi phim so (2-9).
// Tra ve danh sach rong neu input rong hoac chua ky tu khong hop le ('0', '1', ...).
std::vector<std::string> findKeypadCombinations(const std::string& digits) {
    std::vector<std::string> results;
    if (digits.empty()) {
        return results;
    }

    static const std::vector<std::string> keypad = {
        "",     // 0
        "",     // 1
        "ABC",  // 2
        "DEF",  // 3
        "GHI",  // 4
        "JKL",  // 5
        "MNO",  // 6
        "PQRS", // 7
        "TUV",  // 8
        "WXYZ"  // 9
    };

    // Kiem tra tat ca chu so phai nam trong khoang '2'..'9'
    for (size_t i = 0; i < digits.size(); ++i) {
        if (digits[i] < '2' || digits[i] > '9') {
            return results;
        }
    }

    std::string current;
    current.reserve(digits.size());
    backtrackKeypad(digits, 0, keypad, current, results);
    return results;
}

void printVector(const std::vector<std::string>& vec) {
    std::cout << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << "\"" << vec[i] << "\"";
        if (i + 1 < vec.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

struct TestCase {
    std::string digits;
    std::vector<std::string> expected;
};

int main() {
    std::vector<TestCase> tests = {
        {
            "23",
            {"AD", "AE", "AF", "BD", "BE", "BF", "CD", "CE", "CF"}
        },
        {
            "",
            {}
        },
        {
            "7",
            {"P", "Q", "R", "S"}
        },
        {
            "22",
            {"AA", "AB", "AC", "BA", "BB", "BC", "CA", "CB", "CC"}
        },
        {
            "203",
            {}
        }
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        std::vector<std::string> output = findKeypadCombinations(tests[i].digits);
        std::cout << "Test " << (i + 1)
                  << " | Input: \"" << tests[i].digits << "\""
                  << " | Output: ";
        printVector(output);
        std::cout << " | Expected: ";
        printVector(tests[i].expected);
        std::cout << "\n";
        assert(output == tests[i].expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
