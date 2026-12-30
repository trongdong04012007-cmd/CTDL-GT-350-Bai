#include <cassert>
#include <iostream>
#include <string>
#include <utility>

// Cach 1: De quy tai cho (In-place) bang hai con tro left va right
void reverseRecursiveHelper(std::string& s, int left, int right) {
    // Dieu kien dung: khi hai con tro gap nhau hoac vuot qua nhau
    if (left >= right) {
        return;
    }
    std::swap(s[left], s[right]);
    // Goi de quy thu hep pham vi vao giua
    reverseRecursiveHelper(s, left + 1, right - 1);
}

void reverseUsingRecursion(std::string& s) {
    if (s.empty()) {
        return;
    }
    reverseRecursiveHelper(s, 0, static_cast<int>(s.size()) - 1);
}

// Cach 2: De quy tra ve chuoi moi tu chi so hien tai
std::string reverseRecursiveReturn(const std::string& s, int idx) {
    if (idx < 0) {
        return "";
    }
    return s[idx] + reverseRecursiveReturn(s, idx - 1);
}

int main() {
    // Test 1: Truong hop co ban
    {
        std::string s1 = "algorithm";
        std::string r1 = reverseRecursiveReturn(s1, static_cast<int>(s1.size()) - 1);
        reverseUsingRecursion(s1);

        std::string s2 = "C++11";
        reverseUsingRecursion(s2);

        std::cout << "Test 1 | Input: \"algorithm\" & \"C++11\"\n";
        std::cout << "Output: \"" << s1 << "\" & \"" << s2 << "\"\n";
        std::cout << "Expected: \"mhtirogla\" & \"11++C\"\n\n";

        assert(s1 == "mhtirogla" && r1 == "mhtirogla");
        assert(s2 == "11++C");
    }

    // Test 2: Truong hop bien - chuoi rong va chuoi 1 ky tu
    {
        std::string sEmpty = "";
        std::string rEmpty = reverseRecursiveReturn(sEmpty, static_cast<int>(sEmpty.size()) - 1);
        reverseUsingRecursion(sEmpty);

        std::string sSingle = "X";
        std::string rSingle = reverseRecursiveReturn(sSingle, static_cast<int>(sSingle.size()) - 1);
        reverseUsingRecursion(sSingle);

        std::cout << "Test 2 | Input: \"\" & \"X\"\n";
        std::cout << "Output: \"" << sEmpty << "\" & \"" << sSingle << "\"\n";
        std::cout << "Expected: \"\" & \"X\"\n\n";

        assert(sEmpty == "" && rEmpty == "");
        assert(sSingle == "X" && rSingle == "X");
    }

    // Test 3: Truong hop dac biet - palindrome, ky tu trung lap va khoang trang
    {
        std::string sPal = "madam";
        reverseUsingRecursion(sPal);

        std::string sDup = "aabbcc";
        reverseUsingRecursion(sDup);

        std::string sSpace = "Data Structures";
        std::string rSpace = reverseRecursiveReturn(sSpace, static_cast<int>(sSpace.size()) - 1);
        reverseUsingRecursion(sSpace);

        std::cout << "Test 3 | Input: \"madam\", \"aabbcc\", \"Data Structures\"\n";
        std::cout << "Output: \"" << sPal << "\", \"" << sDup << "\", \"" << sSpace << "\"\n";
        std::cout << "Expected: \"madam\", \"ccbbaa\", \"serutcurtS ataD\"\n\n";

        assert(sPal == "madam");
        assert(sDup == "ccbbaa");
        assert(sSpace == "serutcurtS ataD" && rSpace == "serutcurtS ataD");
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
