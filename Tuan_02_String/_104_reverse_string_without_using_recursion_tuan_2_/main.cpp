#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <utility>

// Cach 1 (toi uu): Dao nguoc chuoi tai cho khong dung de quy bang hai con tro (Two Pointers)
void reverseIterativeInPlace(std::string& s) {
    int left = 0;
    int right = static_cast<int>(s.size()) - 1;
    while (left < right) {
        std::swap(s[left], s[right]);
        ++left;
        --right;
    }
}

// Cach 2: Dao nguoc chuoi khong dung de quy bang ngan xep (Stack)
std::string reverseUsingStack(const std::string& s) {
    std::stack<char> st;
    for (size_t i = 0; i < s.size(); ++i) {
        st.push(s[i]);
    }

    std::string reversed;
    reversed.reserve(s.size());
    while (!st.empty()) {
        reversed.push_back(st.top());
        st.pop();
    }
    return reversed;
}

int main() {
    // Test 1: Truong hop co ban - chuoi do dai le va chan
    {
        std::string s1 = "Hello, World!";
        std::string s1Copy = s1;
        reverseIterativeInPlace(s1);
        std::string stackOut1 = reverseUsingStack(s1Copy);

        std::string sEven = "abcd";
        reverseIterativeInPlace(sEven);

        std::cout << "Test 1 | Input: \"Hello, World!\" & \"abcd\"\n";
        std::cout << "Output: \"" << s1 << "\" & \"" << sEven << "\"\n";
        std::cout << "Expected: \"!dlroW ,olleH\" & \"dcba\"\n\n";

        assert(s1 == "!dlroW ,olleH");
        assert(stackOut1 == "!dlroW ,olleH");
        assert(sEven == "dcba");
    }

    // Test 2: Truong hop bien - chuoi rong va chuoi 1 ky tu
    {
        std::string sEmpty = "";
        reverseIterativeInPlace(sEmpty);
        std::string stackEmpty = reverseUsingStack("");

        std::string sSingle = "A";
        reverseIterativeInPlace(sSingle);
        std::string stackSingle = reverseUsingStack("A");

        std::cout << "Test 2 | Input: \"\" & \"A\"\n";
        std::cout << "Output: \"" << sEmpty << "\" & \"" << sSingle << "\"\n";
        std::cout << "Expected: \"\" & \"A\"\n\n";

        assert(sEmpty == "" && stackEmpty == "");
        assert(sSingle == "A" && stackSingle == "A");
    }

    // Test 3: Truong hop dac biet - chuoi doi xung (palindrome), khoang trang va so
    {
        std::string sPal = "racecar";
        reverseIterativeInPlace(sPal);

        std::string sMixed = "123 456 789";
        std::string stackMixed = reverseUsingStack(sMixed);
        reverseIterativeInPlace(sMixed);

        std::cout << "Test 3 | Input: \"racecar\" & \"123 456 789\"\n";
        std::cout << "Output: \"" << sPal << "\" & \"" << sMixed << "\"\n";
        std::cout << "Expected: \"racecar\" & \"987 654 321\"\n\n";

        assert(sPal == "racecar");
        assert(sMixed == "987 654 321");
        assert(stackMixed == "987 654 321");
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
