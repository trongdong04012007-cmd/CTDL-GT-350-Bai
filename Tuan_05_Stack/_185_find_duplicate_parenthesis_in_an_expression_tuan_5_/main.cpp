#include <cassert>
#include <cstddef>
#include <iostream>
#include <stack>
#include <string>

// Kiem tra bieu thuc can bang co chua cap ngoac don trung lap hay khong
bool hasDuplicateParenthesis(const std::string& expr) {
    std::stack<char> st;

    for (std::size_t i = 0; i < expr.size(); ++i) {
        char ch = expr[i];

        if (ch != ')') {
            // Day moi ky tu khac ')' vao ngan xep
            st.push(ch);
        } else {
            // Dem so ky tu nam giua cap '(' va ')' hien tai
            int elementsInside = 0;
            while (!st.empty() && st.top() != '(') {
                st.pop();
                ++elementsInside;
            }

            // Neu gap '(' ngay lap tuc (khong co toan hang/toan tu nao ben trong),
            // nghia la co cap ngoac trung thua hoac cap ngoac rong ()
            if (elementsInside < 1) {
                return true;
            }

            // Loai bo dau '(' tuong ung khoi ngan xep
            if (!st.empty()) {
                st.pop();
            }
        }
    }

    return false;
}

void runTest(int testId, const std::string& expr, bool expected) {
    bool result = hasDuplicateParenthesis(expr);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: \"" << expr << "\"\n";
    std::cout << "Output: " << (result ? "true" : "false") << "\n";
    std::cout << "Expected: " << (expected ? "true" : "false") << "\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: Co cap ngoac boc ngoai trung lap ((x+y))
    runTest(1, "((x+y))", true);

    // Test 2: Bieu thuc hop le khong co ngoac trung lap
    runTest(2, "(a+b)+(c+d)", false);

    // Test 3: Truong hop phuc tap co ngoac long trung o giua
    runTest(3, "((x+y)+((z)))", true);

    // Test 4: Truong hop bien - ngoac don le hoac chuoi rong khong trung
    runTest(4, "(x+y)", false);
    runTest(5, "", false);

    std::cout << "All tests passed!\n";
    return 0;
}
