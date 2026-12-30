#include <cassert>
#include <iostream>
#include <string>

// Tim so lan dao nguoc ngoac it nhat ('{' <-> '}') de bieu thuc can bang.
// Tra ve -1 neu khong the can bang (do dai le).
int findMinInversions(const std::string& exp) {
    int n = (int)exp.length();
    // Bieu thuc co do dai le khong bao gio co the can bang
    if (n % 2 != 0) {
        return -1;
    }

    int inversions = 0;
    int openCount = 0;

    for (int i = 0; i < n; ++i) {
        if (exp[i] == '{') {
            ++openCount;
        } else {
            // Neu co dau '{' dang mo truoc do thi ghep cap hop le
            if (openCount > 0) {
                --openCount;
            } else {
                // Khong co '{' de ghep -> bat buoc dao '}' thanh '{'
                ++inversions;
                openCount = 1;
            }
        }
    }

    // So dau '{' con du (luon chan) can dao mot nua thanh '}'
    inversions += openCount / 2;
    return inversions;
}

void runTest(int testId, const std::string& input, int expected) {
    int output = findMinInversions(input);
    std::cout << "Test " << testId
              << " | Input: \"" << input << "\""
              << " | Output: " << output
              << " | Expected: " << expected
              << std::endl;
    assert(output == expected);
}

int main() {
    runTest(1, "{{}{{}{", -1);
    runTest(2, "{{}{{{", 2);
    runTest(3, "}{{}}{", 2);
    runTest(4, "{{}}", 0);
    runTest(5, "}}}{", 3);
    runTest(6, "", 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
