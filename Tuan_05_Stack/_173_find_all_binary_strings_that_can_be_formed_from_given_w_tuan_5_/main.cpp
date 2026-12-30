#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

void printStringVector(const std::vector<std::string>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << "\"" << v[i] << "\"";
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Sinh tat ca chuoi nhi phan tu mau co ky tu dai dien '?' bang Stack
std::vector<std::string> generateBinaryStrings(const std::string& pattern) {
    std::vector<std::string> result;
    std::stack<std::string> st;
    st.push(pattern);

    while (!st.empty()) {
        std::string curr = st.top();
        st.pop();

        // Tim vi tri dau tien cua ky tu '?'
        size_t pos = curr.find('?');
        if (pos == std::string::npos) {
            // Khong con '?' -> da la chuoi nhi phan hoan chinh
            result.push_back(curr);
        } else {
            // Day '1' truoc, '0' sau de '0' duoc lay ra truoc (thu tu tu dien)
            curr[pos] = '1';
            st.push(curr);

            curr[pos] = '0';
            st.push(curr);
        }
    }

    return result;
}

void runTest(int testId,
             const std::string& pattern,
             const std::vector<std::string>& expected) {
    std::vector<std::string> output = generateBinaryStrings(pattern);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : \"" << pattern << "\"\n";
    std::cout << "  Output  : ";
    printStringVector(output);
    std::cout << "\n  Expected: ";
    printStringVector(expected);
    std::cout << "\n";

    assert(output == expected);
}

int main() {
    // Test 1: Mau hon hop co 2 ky tu '?'
    runTest(1, "1?0?", {"1000", "1001", "1100", "1101"});

    // Test 2: Mau toan ky tu '?'
    runTest(2, "??", {"00", "01", "10", "11"});

    // Test 3: Mau khong co '?' va mau rong
    runTest(3, "1010", {"1010"});
    runTest(4, "", {""});

    // Test 4: Mau co 3 ky tu '?' o cac vi tri khac nhau
    runTest(5, "?1?0?", {
        "01000", "01001", "01100", "01101",
        "11000", "11001", "11100", "11101"
    });

    std::cout << "All tests passed!\n";
    return 0;
}
