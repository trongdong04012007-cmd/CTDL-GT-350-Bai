#include <cassert>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>

// Kiem tra ky tu co phai la cap ngoac khop nhau hay khong
bool isMatchingPair(char openCh, char closeCh) {
    return (openCh == '(' && closeCh == ')') ||
           (openCh == '[' && closeCh == ']') ||
           (openCh == '{' && closeCh == '}');
}

// Kiem tra bieu thuc co can bang dau ngoac hay khong
bool isBalancedExpression(const std::string& expr) {
    std::stack<char> st;

    for (std::size_t i = 0; i < expr.size(); ++i) {
        char ch = expr[i];

        // Neu la ngoac mo thi day vao ngan xep
        if (ch == '(' || ch == '[' || ch == '{') {
            st.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            // Gap ngoac dong nhung ngan xep rong hoac khong khop ngoac mo tren dinh
            if (st.empty() || !isMatchingPair(st.top(), ch)) {
                return false;
            }
            st.pop();
        }
        // Cac ky tu khac (toan hang, toan tu, khoang trang) duoc bo qua
    }

    // Bieu thuc can bang khi va chi khi khong con ngoac mo chua duoc dong
    return st.empty();
}

void runTest(int testId, const std::string& expr, bool expected) {
    bool result = isBalancedExpression(expr);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: \"" << expr << "\"\n";
    std::cout << "Output: " << (result ? "true" : "false") << "\n";
    std::cout << "Expected: " << (expected ? "true" : "false") << "\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: Truong hop co ban can bang nhieu loai ngoac
    runTest(1, "{()}[{}]", true);

    // Test 2: Bieu thuc toan hoc hop le co toan hang va toan tu
    runTest(2, "(a + b) * [c - {d / e}]", true);

    // Test 3: Sai thu tu dong ngoac (khong can bang)
    runTest(3, "{[(])}", false);

    // Test 4: Truong hop bien - chuoi rong va ngoac du thua
    runTest(4, "", true);
    runTest(5, "(((", false);
    runTest(6, ")]", false);

    std::cout << "All tests passed!\n";
    return 0;
}
