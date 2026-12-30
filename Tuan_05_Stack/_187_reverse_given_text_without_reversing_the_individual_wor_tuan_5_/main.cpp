#include <cassert>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>

// Dao nguoc thu tu cac tu trong van ban ma giu nguyen thu tu ky tu trong moi tu
std::string reverseWordsOrder(const std::string& text) {
    std::stack<std::string> wordStack;
    std::istringstream iss(text);
    std::string word;

    // Day tung tu vao ngan xep
    while (iss >> word) {
        wordStack.push(word);
    }

    // Pop lan luot cac tu de ghep thanh chuoi dao nguoc thu tu tu
    std::string result;
    while (!wordStack.empty()) {
        result += wordStack.top();
        wordStack.pop();
        if (!wordStack.empty()) {
            result += ' ';
        }
    }

    return result;
}

void runTest(int testId, const std::string& text, const std::string& expected) {
    std::string result = reverseWordsOrder(text);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: \"" << text << "\"\n";
    std::cout << "Output: \"" << result << "\"\n";
    std::cout << "Expected: \"" << expected << "\"\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: Cau nhieu tu chuan
    runTest(1, "Technical Interview Preparation", "Preparation Interview Technical");

    // Test 2: Chuoi co khoang trang thua o dau, giua, cuoi
    runTest(2, "  Data   Structures and   Algorithms  ", "Algorithms and Structures Data");

    // Test 3: Truong hop bien - chi co 1 tu va chuoi rong
    runTest(3, "Stack", "Stack");
    runTest(4, "", "");
    runTest(5, "    ", "");

    std::cout << "All tests passed!\n";
    return 0;
}
