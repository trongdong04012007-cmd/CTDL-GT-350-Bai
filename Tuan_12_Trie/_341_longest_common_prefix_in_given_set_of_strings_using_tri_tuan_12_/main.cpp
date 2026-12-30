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

class LcpTrie {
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
    LcpTrie() : root(new TrieNode()) {}

    ~LcpTrie() {
        destroy(root);
    }

    LcpTrie(const LcpTrie&) = delete;
    LcpTrie& operator=(const LcpTrie&) = delete;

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

    // Di theo duong doc nhat tu root cho den khi re nhanh hoac gap ket thuc cua mot tu
    std::string findLcp() const {
        std::string lcp;
        const TrieNode* curr = root;
        while (curr != nullptr && !curr->isEnd && curr->children.size() == 1) {
            std::unordered_map<char, TrieNode*>::const_iterator it = curr->children.begin();
            lcp.push_back(it->first);
            curr = it->second;
        }
        return lcp;
    }
};

std::string longestCommonPrefix(const std::vector<std::string>& strs) {
    if (strs.empty()) {
        return "";
    }
    LcpTrie trie;
    for (size_t i = 0; i < strs.size(); ++i) {
        if (strs[i].empty()) {
            return "";
        }
        trie.insert(strs[i]);
    }
    return trie.findLcp();
}

int main() {
    // Test 1: Tap chuoi co tien to chung ro rang
    {
        std::vector<std::string> strs = {"codable", "code", "coder", "coding"};
        std::string output = longestCommonPrefix(strs);
        std::string expected = "cod";

        std::cout << "Test 1:\n";
        std::cout << "  Input: {\"codable\", \"code\", \"coder\", \"coding\"}\n";
        std::cout << "  Output: \"" << output << "\", Expected: \"" << expected << "\"\n";
        assert(output == expected);
    }

    // Test 2: Khong co tien to chung & mot chuoi la tien to cua cac chuoi con lai
    {
        std::vector<std::string> noCommon = {"dog", "racecar", "car"};
        std::vector<std::string> prefixWord = {"flower", "flow", "flowerbed"};

        std::string out1 = longestCommonPrefix(noCommon);
        std::string out2 = longestCommonPrefix(prefixWord);

        std::cout << "Test 2:\n";
        std::cout << "  Input 2a: {\"dog\", \"racecar\", \"car\"} -> Output: \"" << out1
                  << "\", Expected: \"\"\n";
        std::cout << "  Input 2b: {\"flower\", \"flow\", \"flowerbed\"} -> Output: \"" << out2
                  << "\", Expected: \"flow\"\n";
        assert(out1 == "");
        assert(out2 == "flow");
    }

    // Test 3: Truong hop bien - mang rong, chua chuoi rong, 1 phan tu, cac chuoi giong het nhau
    {
        std::vector<std::string> emptyVec;
        std::vector<std::string> withEmptyStr = {"abc", "", "ab"};
        std::vector<std::string> singleStr = {"alone"};
        std::vector<std::string> allIdentical = {"trie", "trie", "trie"};

        std::string outEmpty = longestCommonPrefix(emptyVec);
        std::string outWithEmpty = longestCommonPrefix(withEmptyStr);
        std::string outSingle = longestCommonPrefix(singleStr);
        std::string outIdentical = longestCommonPrefix(allIdentical);

        std::cout << "Test 3:\n";
        std::cout << "  3a (empty vec): \"" << outEmpty << "\" (Expected \"\")\n";
        std::cout << "  3b (has empty str): \"" << outWithEmpty << "\" (Expected \"\")\n";
        std::cout << "  3c (single str): \"" << outSingle << "\" (Expected \"alone\")\n";
        std::cout << "  3d (all identical): \"" << outIdentical << "\" (Expected \"trie\")\n";

        assert(outEmpty == "");
        assert(outWithEmpty == "");
        assert(outSingle == "alone");
        assert(outIdentical == "trie");
    }

    std::cout << "All tests passed!\n";
    return 0;
}
