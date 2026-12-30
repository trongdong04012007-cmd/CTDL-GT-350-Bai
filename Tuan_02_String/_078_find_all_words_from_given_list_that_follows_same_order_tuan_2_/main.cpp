#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Kiem tra chuoi word co cung mau cau truc ky tu (song anh) voi pattern hay khong
bool matchesPattern(const std::string& word, const std::string& pattern) {
    if (word.size() != pattern.size()) {
        return false;
    }

    // Dung mang co dinh 256 phan tu cho bang ma ASCII (0 nghia la chua anh xa)
    char pToW[256] = {0};
    char wToP[256] = {0};

    for (size_t i = 0; i < pattern.size(); ++i) {
        unsigned char pChar = static_cast<unsigned char>(pattern[i]);
        unsigned char wChar = static_cast<unsigned char>(word[i]);

        if (pToW[pChar] == 0 && wToP[wChar] == 0) {
            pToW[pChar] = static_cast<char>(wChar);
            wToP[wChar] = static_cast<char>(pChar);
        } else if (pToW[pChar] != static_cast<char>(wChar) ||
                   wToP[wChar] != static_cast<char>(pChar)) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> findMatchingWords(const std::vector<std::string>& words,
                                           const std::string& pattern) {
    std::vector<std::string> result;
    for (size_t i = 0; i < words.size(); ++i) {
        if (matchesPattern(words[i], pattern)) {
            result.push_back(words[i]);
        }
    }
    return result;
}

void printVector(const std::vector<std::string>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << v[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban voi mau "moon"
    {
        std::vector<std::string> words;
        words.push_back("leet");
        words.push_back("abcd");
        words.push_back("loot");
        words.push_back("geek");
        words.push_back("cool");
        words.push_back("for");
        words.push_back("noon");
        words.push_back("otto");
        words.push_back("mess");

        std::string pattern = "moon";

        std::vector<std::string> expected;
        expected.push_back("leet");
        expected.push_back("loot");
        expected.push_back("geek");
        expected.push_back("cool");

        std::vector<std::string> out = findMatchingWords(words, pattern);
        std::cout << "Test 1\nInput: pattern = \"moon\", words = 9 words\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien - pattern rong va tu rong
    {
        std::vector<std::string> words;
        words.push_back("");
        words.push_back("a");
        std::string pattern = "";

        std::vector<std::string> expected;
        expected.push_back("");

        std::vector<std::string> out = findMatchingWords(words, pattern);
        std::cout << "Test 2\nInput: pattern = \"\", words = [\"\", \"a\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop dac biet - khong co tu nao khop (vi pham song anh)
    {
        std::vector<std::string> words;
        words.push_back("aaa");
        words.push_back("abc");
        words.push_back("ab");
        std::string pattern = "aba";

        std::vector<std::string> expected;

        std::vector<std::string> out = findMatchingWords(words, pattern);
        std::cout << "Test 3\nInput: pattern = \"aba\", words = [\"aaa\", \"abc\", \"ab\"]\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
