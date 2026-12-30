#include <cassert>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

// Kiem tra chuoi token co phai la mot so nguyen (bao gom so am nhu "-5") hay khong
bool isIntegerToken(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token.size() == 1) {
            return false;
        }
        start = 1;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

// Thuc hien phep toan hai ngoi tren hai toan hang lay tu ngan xep
int applyOperator(int leftOperand, int rightOperand, char op) {
    switch (op) {
        case '+':
            return leftOperand + rightOperand;
        case '-':
            return leftOperand - rightOperand;
        case '*':
            return leftOperand * rightOperand;
        case '/':
            if (rightOperand == 0) {
                throw std::runtime_error("Division by zero");
            }
            return leftOperand / rightOperand;
        default:
            throw std::invalid_argument("Unsupported operator");
    }
}

// Tinh gia tri bieu thuc hau to (Postfix)
// Ho tro ca bieu thuc tach bang khoang trang (so nhieu chu so, so am)
// va bieu thuc viet lien cho cac so co 1 chu so (vi du: "138*+")
int evaluatePostfix(const std::string& expr) {
    std::stack<int> st;
    bool hasWhitespace = false;

    for (std::size_t i = 0; i < expr.size(); ++i) {
        if (std::isspace(static_cast<unsigned char>(expr[i]))) {
            hasWhitespace = true;
            break;
        }
    }

    if (hasWhitespace) {
        std::istringstream iss(expr);
        std::string token;
        while (iss >> token) {
            if (isIntegerToken(token)) {
                std::istringstream numStream(token);
                int value = 0;
                numStream >> value;
                st.push(value);
            } else if (token.size() == 1) {
                assert(st.size() >= 2);
                int right = st.top();
                st.pop();
                int left = st.top();
                st.pop();
                st.push(applyOperator(left, right, token[0]));
            } else {
                throw std::invalid_argument("Invalid token in postfix expression");
            }
        }
    } else {
        // Bieu thuc viet lien tung ky tu cho toan hang 1 chu so
        for (std::size_t i = 0; i < expr.size(); ++i) {
            char ch = expr[i];
            if (std::isdigit(static_cast<unsigned char>(ch))) {
                st.push(ch - '0');
            } else {
                assert(st.size() >= 2);
                int right = st.top();
                st.pop();
                int left = st.top();
                st.pop();
                st.push(applyOperator(left, right, ch));
            }
        }
    }

    assert(st.size() == 1);
    return st.top();
}

void runTest(int testId, const std::string& expr, int expected) {
    int result = evaluatePostfix(expr);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: \"" << expr << "\"\n";
    std::cout << "Output: " << result << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: Bieu thuc hau to viet lien (1 + 3 * 8 = 25)
    runTest(1, "138*+", 25);

    // Test 2: Bieu thuc viet lien co tru va nhan (5 * 4 + 5) / 5 -> dung "545*+5/" = 5
    runTest(2, "545*+5/", 5);

    // Test 3: Bieu thuc tach bang khoang trang voi so nhieu chu so va so am
    // (-10 + 2 * 8) - 3 = 3
    runTest(3, "-10 2 8 * + 3 -", 3);

    // Test 4: Truong hop bien - chi co mot so duy nhat
    runTest(4, "7", 7);

    std::cout << "All tests passed!\n";
    return 0;
}
