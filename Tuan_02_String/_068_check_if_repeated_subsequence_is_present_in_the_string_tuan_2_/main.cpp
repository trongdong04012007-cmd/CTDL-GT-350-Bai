#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>

// Kiem tra chuoi co chua day con lap lai (Repeated Subsequence) do dai >= 2 hay khong.
// Hai day con duoc coi la lap lai neu giong nhau ve ky tu nhung khac chi so tai moi vi tri tuong ung.
bool isPalindrome(const std::string& s) {
    int left = 0;
    int right = static_cast<int>(s.size()) - 1;
    while (left < right) {
        if (s[left] != s[right]) {
            return false;
        }
        ++left;
        --right;
    }
    return true;
}

bool hasRepeatedSubsequence(const std::string& s) {
    std::unordered_map<char, int> freq;
    for (size_t i = 0; i < s.size(); ++i) {
        ++freq[s[i]];
        // Neu co ky tu xuat hien >= 3 lan, luon ton tai day con do dai 2 lap lai (vd: "cc")
        if (freq[s[i]] >= 3) {
            return true;
        }
    }

    // Chi giu lai cac ky tu xuat hien dung 2 lan
    std::string filtered;
    filtered.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (freq[s[i]] >= 2) {
            filtered.push_back(s[i]);
        }
    }

    // Neu chuoi sau khi loc KHONG doi xung -> ton tai it nhat 1 cap ky tu khong long nhau -> co lap lai
    return !isPalindrome(filtered);
}

int main() {
    // Test 1: Co day con lap lai ("XYBAXB" -> "XB" lap lai o (0,2) va (4,5))
    {
        std::string s = "XYBAXB";
        bool result = hasRepeatedSubsequence(s);
        bool expected = true;
        std::cout << "Test 1 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 2: Chuoi doi xung voi moi ky tu xuat hien <= 2 lan ("ABBA" -> khong co day con lap lai hop le)
    {
        std::string s = "ABBA";
        bool result = hasRepeatedSubsequence(s);
        bool expected = false;
        std::cout << "Test 2 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 3: Truong hop bien - chuoi rong "", 1 ky tu "A", va khong trung lap "ABC"
    {
        bool resEmpty = hasRepeatedSubsequence("");
        bool resOne = hasRepeatedSubsequence("A");
        bool resUnique = hasRepeatedSubsequence("ABC");
        std::cout << "Test 3 - Input: \"\", \"A\", \"ABC\"\n";
        std::cout << "  Output: " << (resEmpty ? "true" : "false") << ", "
                  << (resOne ? "true" : "false") << ", "
                  << (resUnique ? "true" : "false")
                  << " | Expected: false, false, false\n";
        assert(resEmpty == false);
        assert(resOne == false);
        assert(resUnique == false);
    }

    // Test 4: Truong hop dac biet - co ky tu xuat hien 3 lan trong chuoi doi xung ("AA" -> false, "AAA" -> true)
    {
        bool resTwoA = hasRepeatedSubsequence("AA");
        bool resThreeA = hasRepeatedSubsequence("AAA");
        std::cout << "Test 4 - Input: \"AA\" and \"AAA\"\n";
        std::cout << "  Output: " << (resTwoA ? "true" : "false") << ", "
                  << (resThreeA ? "true" : "false")
                  << " | Expected: false, true\n";
        assert(resTwoA == false);
        assert(resThreeA == true);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
