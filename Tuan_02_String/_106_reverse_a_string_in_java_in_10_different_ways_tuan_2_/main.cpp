#include <algorithm>
#include <cassert>
#include <deque>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

// Cach 1: Hai con tro hoan doi tai cho (Two Pointers + std::swap)
std::string reverseWay1TwoPointers(std::string s) {
    int left = 0;
    int right = static_cast<int>(s.size()) - 1;
    while (left < right) {
        std::swap(s[left], s[right]);
        ++left;
        --right;
    }
    return s;
}

// Cach 2: Dung ham thu vien chuan std::reverse
std::string reverseWay2StdReverse(std::string s) {
    std::reverse(s.begin(), s.end());
    return s;
}

// Cach 3: Khoi tao chuoi moi bang Reverse Iterators (rbegin -> rend)
std::string reverseWay3ReverseIterator(const std::string& s) {
    return std::string(s.rbegin(), s.rend());
}

// Cach 4: Duyet nguoc tu cuoi ve dau va noi vao chuoi ket qua
std::string reverseWay4BackwardLoop(const std::string& s) {
    std::string res;
    res.reserve(s.size());
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
        res.push_back(s[i]);
    }
    return res;
}

// Cach 5: Su dung ngan xep std::stack<char>
std::string reverseWay5Stack(const std::string& s) {
    std::stack<char> st;
    for (size_t i = 0; i < s.size(); ++i) {
        st.push(s[i]);
    }
    std::string res;
    res.reserve(s.size());
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    return res;
}

// Cach 6: Su dung de quy hai con tro
void reverseRecursiveHelper(std::string& s, int left, int right) {
    if (left >= right) {
        return;
    }
    std::swap(s[left], s[right]);
    reverseRecursiveHelper(s, left + 1, right - 1);
}

std::string reverseWay6Recursion(std::string s) {
    if (!s.empty()) {
        reverseRecursiveHelper(s, 0, static_cast<int>(s.size()) - 1);
    }
    return s;
}

// Cach 7: Hoan doi bang phep toan bit XOR (chi ap dung khi left < right)
std::string reverseWay7XorSwap(std::string s) {
    int left = 0;
    int right = static_cast<int>(s.size()) - 1;
    while (left < right) {
        s[left] = static_cast<char>(s[left] ^ s[right]);
        s[right] = static_cast<char>(s[left] ^ s[right]);
        s[left] = static_cast<char>(s[left] ^ s[right]);
        ++left;
        --right;
    }
    return s;
}

// Cach 8: Chuyen sang mang std::vector<char> roi dao nguoc (tuong duong char[] / Collections.reverse)
std::string reverseWay8CharVector(const std::string& s) {
    std::vector<char> buf(s.begin(), s.end());
    std::reverse(buf.begin(), buf.end());
    return std::string(buf.begin(), buf.end());
}

// Cach 9: Dung std::deque<char> day tung ky tu vao dau (push_front)
std::string reverseWay9Deque(const std::string& s) {
    std::deque<char> dq;
    for (size_t i = 0; i < s.size(); ++i) {
        dq.push_front(s[i]);
    }
    return std::string(dq.begin(), dq.end());
}

// Cach 10: Dung std::ostringstream ghi nguoc (tuong duong StringBuilder trong Java)
std::string reverseWay10StringStream(const std::string& s) {
    std::ostringstream oss;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
        oss << s[i];
    }
    return oss.str();
}

// Kiem tra tat ca 10 cach deu cho cung ket qua mong doi
void verifyAll10Ways(const std::string& input, const std::string& expected) {
    std::string r1 = reverseWay1TwoPointers(input);
    std::string r2 = reverseWay2StdReverse(input);
    std::string r3 = reverseWay3ReverseIterator(input);
    std::string r4 = reverseWay4BackwardLoop(input);
    std::string r5 = reverseWay5Stack(input);
    std::string r6 = reverseWay6Recursion(input);
    std::string r7 = reverseWay7XorSwap(input);
    std::string r8 = reverseWay8CharVector(input);
    std::string r9 = reverseWay9Deque(input);
    std::string r10 = reverseWay10StringStream(input);

    assert(r1 == expected);
    assert(r2 == expected);
    assert(r3 == expected);
    assert(r4 == expected);
    assert(r5 == expected);
    assert(r6 == expected);
    assert(r7 == expected);
    assert(r8 == expected);
    assert(r9 == expected);
    assert(r10 == expected);
}

int main() {
    // Test 1: Truong hop co ban
    {
        std::string in1 = "Antigravity C++";
        std::string exp1 = "++C ytivargitnA";
        verifyAll10Ways(in1, exp1);

        std::cout << "Test 1 | Input: \"" << in1 << "\"\n";
        std::cout << "Output (all 10 ways): \"" << reverseWay1TwoPointers(in1) << "\"\n";
        std::cout << "Expected: \"" << exp1 << "\"\n\n";
    }

    // Test 2: Truong hop bien - chuoi rong, 1 ky tu, 2 ky tu
    {
        verifyAll10Ways("", "");
        verifyAll10Ways("Z", "Z");
        verifyAll10Ways("ab", "ba");

        std::cout << "Test 2 | Input: \"\", \"Z\", \"ab\"\n";
        std::cout << "Output (all 10 ways): \"\", \"Z\", \"ba\"\n";
        std::cout << "Expected: \"\", \"Z\", \"ba\"\n\n";
    }

    // Test 3: Truong hop dac biet - palindrome, khoang trang dau/cuoi va ky tu trung lap
    {
        std::string in3a = "level";
        std::string exp3a = "level";
        verifyAll10Ways(in3a, exp3a);

        std::string in3b = "  aabb  ";
        std::string exp3b = "  bbaa  ";
        verifyAll10Ways(in3b, exp3b);

        std::cout << "Test 3 | Input: \"level\" & \"  aabb  \"\n";
        std::cout << "Output (all 10 ways): \"" << reverseWay1TwoPointers(in3a) << "\" & \""
                  << reverseWay1TwoPointers(in3b) << "\"\n";
        std::cout << "Expected: \"level\" & \"  bbaa  \"\n\n";
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
