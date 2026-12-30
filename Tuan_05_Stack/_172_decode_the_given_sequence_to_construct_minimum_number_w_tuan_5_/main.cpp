#include <cassert>
#include <iostream>
#include <stack>
#include <string>

// Kiem tra ket qua co hop le voi chuoi I/D va khong lap chu so
bool isValidDecodedNumber(const std::string& seq, const std::string& num) {
    if (num.size() != seq.size() + 1) {
        return false;
    }
    bool used[10] = {false};
    for (size_t i = 0; i < num.size(); ++i) {
        if (num[i] < '1' || num[i] > '9') {
            return false;
        }
        int d = num[i] - '0';
        if (used[d]) {
            return false;
        }
        used[d] = true;
    }
    for (size_t i = 0; i < seq.size(); ++i) {
        if (seq[i] == 'I' && !(num[i] < num[i + 1])) {
            return false;
        }
        if (seq[i] == 'D' && !(num[i] > num[i + 1])) {
            return false;
        }
    }
    return true;
}

// Giai ma chuoi 'I'/'D' thanh so nho nhat khong lap chu so bang Stack
std::string decodeSequence(const std::string& seq) {
    std::string result;
    std::stack<int> st;

    for (size_t i = 0; i <= seq.size(); ++i) {
        // Day chu so tiep theo (tu 1 den n + 1) vao stack
        st.push(static_cast<int>(i) + 1);

        // Khi gap 'I' hoac het chuoi, lay toan bo ra khoi stack
        // de tao doan giam dan cho cac ky tu 'D' truoc do
        if (i == seq.size() || seq[i] == 'I') {
            while (!st.empty()) {
                result.push_back(static_cast<char>('0' + st.top()));
                st.pop();
            }
        }
    }

    return result;
}

void runTest(int testId, const std::string& seq, const std::string& expected) {
    std::string output = decodeSequence(seq);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : \"" << seq << "\"\n";
    std::cout << "  Output  : \"" << output << "\"\n";
    std::cout << "  Expected: \"" << expected << "\"\n";

    assert(output == expected);
    assert(isValidDecodedNumber(seq, output));
}

int main() {
    // Test 1: Chuoi hon hop I va D
    runTest(1, "IIDDIDID", "125437698");
    runTest(2, "IDIDII", "1325467");

    // Test 2: Chuoi rong va chuoi toan I / toan D
    runTest(3, "", "1");
    runTest(4, "III", "1234");
    runTest(5, "DDDD", "54321");

    std::cout << "All tests passed!\n";
    return 0;
}
