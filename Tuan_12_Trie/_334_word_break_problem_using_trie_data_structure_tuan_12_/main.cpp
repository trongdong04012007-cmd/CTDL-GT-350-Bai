#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEnd;

    TrieNode() : isEnd(false) {}
};

class Trie {
private:
    TrieNode* root;

    void destroy(TrieNode* node) {
        if (node == nullptr) {
            return;
        }
        for (std::unordered_map<char, TrieNode*>::iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            destroy(it->second);
        }
        delete node;
    }

public:
    Trie() : root(new TrieNode()) {}

    ~Trie() {
        destroy(root);
    }

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    // Chen mot tu vao Trie
    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = word[i];
            if (curr->children.find(c) == curr->children.end()) {
                curr->children[c] = new TrieNode();
            }
            curr = curr->children[c];
        }
        curr->isEnd = true;
    }

    TrieNode* getRoot() const {
        return root;
    }
};

// Kiem tra chuoi s co the tach thanh cac tu trong tu dien hay khong (Trie + DP)
bool wordBreak(const std::string& s, const std::vector<std::string>& dict) {
    if (s.empty()) {
        return true;
    }
    if (dict.empty()) {
        return false;
    }

    Trie trie;
    for (size_t i = 0; i < dict.size(); ++i) {
        if (!dict[i].empty()) {
            trie.insert(dict[i]);
        }
    }

    int n = static_cast<int>(s.size());
    std::vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 0; i < n; ++i) {
        if (!dp[i]) {
            continue;
        }
        // Duyet tren Trie tu vi tri i de tim tat ca tien to khop trong tu dien
        TrieNode* curr = trie.getRoot();
        for (int j = i; j < n; ++j) {
            std::unordered_map<char, TrieNode*>::iterator it = curr->children.find(s[j]);
            if (it == curr->children.end()) {
                break;
            }
            curr = it->second;
            if (curr->isEnd) {
                dp[j + 1] = true;
            }
        }
        if (dp[n]) {
            return true;
        }
    }

    return dp[n];
}

int main() {
    // Test 1: Truong hop co ban - tach duoc chuoi thanh nhieu tu
    {
        std::vector<std::string> dict = {
            "i", "like", "sam", "sung", "samsung", "mobile",
            "ice", "cream", "icecream", "man", "go", "mango"
        };
        std::string s = "ilikesamsung";
        bool output = wordBreak(s, dict);
        bool expected = true;
        std::cout << "Test 1:\n";
        std::cout << "  Input: s = \"" << s << "\", dict size = " << dict.size() << "\n";
        std::cout << "  Output: " << (output ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(output == expected);
    }

    // Test 2: Tai su dung tu va truong hop khong the tach
    {
        std::vector<std::string> dict1 = {"apple", "pen"};
        std::string s1 = "applepenapple";
        bool out1 = wordBreak(s1, dict1);
        bool exp1 = true;

        std::vector<std::string> dict2 = {"cats", "dog", "sand", "and", "cat"};
        std::string s2 = "catsandog";
        bool out2 = wordBreak(s2, dict2);
        bool exp2 = false;

        std::cout << "Test 2:\n";
        std::cout << "  Input 2a: s = \"" << s1 << "\" -> Output: " << (out1 ? "true" : "false")
                  << ", Expected: " << (exp1 ? "true" : "false") << "\n";
        std::cout << "  Input 2b: s = \"" << s2 << "\" -> Output: " << (out2 ? "true" : "false")
                  << ", Expected: " << (exp2 ? "true" : "false") << "\n";
        assert(out1 == exp1);
        assert(out2 == exp2);
    }

    // Test 3: Truong hop bien - chuoi rong, tu dien rong, mot ky tu
    {
        std::vector<std::string> dictEmpty;
        std::vector<std::string> dictSingle = {"a"};
        bool outEmptyStr = wordBreak("", dictEmpty);
        bool outEmptyDict = wordBreak("abc", dictEmpty);
        bool outSingle = wordBreak("aaa", dictSingle);

        std::cout << "Test 3:\n";
        std::cout << "  Input 3a: s = \"\", dict = {} -> Output: " << (outEmptyStr ? "true" : "false")
                  << ", Expected: true\n";
        std::cout << "  Input 3b: s = \"abc\", dict = {} -> Output: " << (outEmptyDict ? "true" : "false")
                  << ", Expected: false\n";
        std::cout << "  Input 3c: s = \"aaa\", dict = {\"a\"} -> Output: " << (outSingle ? "true" : "false")
                  << ", Expected: true\n";
        assert(outEmptyStr == true);
        assert(outEmptyDict == false);
        assert(outSingle == true);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
