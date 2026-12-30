#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <utility>
#include <cassert>

// Cau truc nut cua cay Trie
struct TrieNode {
    std::map<char, TrieNode*> children;
    int count;

    TrieNode() : count(0) {}
};

class WordFrequencyTrie {
private:
    TrieNode* root;

    // Giai phong bo nho cay Trie theo thu tu hau to (post-order)
    void destroy(TrieNode* node) {
        if (!node) return;
        for (std::map<char, TrieNode*>::iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            destroy(it->second);
        }
        delete node;
    }

    // Duyet DFS theo thu tu tu dien de tim tu co tan suat lon nhat
    void dfsMax(const TrieNode* node, std::string& current,
                std::string& bestWord, int& bestCount) const {
        if (!node) return;

        if (node->count > bestCount) {
            bestCount = node->count;
            bestWord = current;
        }

        for (std::map<char, TrieNode*>::const_iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            current.push_back(it->first);
            dfsMax(it->second, current, bestWord, bestCount);
            current.pop_back();
        }
    }

public:
    WordFrequencyTrie() {
        root = new TrieNode();
    }

    ~WordFrequencyTrie() {
        destroy(root);
    }

    // Khong cho phep sao chep de tranh loi giai phong bo nho hai lan
    WordFrequencyTrie(const WordFrequencyTrie&) = delete;
    WordFrequencyTrie& operator=(const WordFrequencyTrie&) = delete;

    // Chen mot tu vao Trie va tang bien dem tan suat
    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char ch = word[i];
            if (curr->children.find(ch) == curr->children.end()) {
                curr->children[ch] = new TrieNode();
            }
            curr = curr->children[ch];
        }
        curr->count += 1;
    }

    // Tim tu xuat hien nhieu nhat (neu hoa tan suat, chon tu nho nhat theo tu dien)
    std::pair<std::string, int> findMaxOccurringWord() const {
        std::string current;
        std::string bestWord;
        int bestCount = 0;
        dfsMax(root, current, bestWord, bestCount);
        return std::make_pair(bestWord, bestCount);
    }
};

std::pair<std::string, int> findMaxWord(const std::vector<std::string>& words) {
    WordFrequencyTrie trie;
    for (size_t i = 0; i < words.size(); ++i) {
        trie.insert(words[i]);
    }
    return trie.findMaxOccurringWord();
}

static void printWords(const std::vector<std::string>& words) {
    std::cout << "[";
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << words[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Tap tu co ban voi mot tu chiem uu the ro ret
    {
        std::vector<std::string> words;
        words.push_back("code");
        words.push_back("coder");
        words.push_back("coding");
        words.push_back("codable");
        words.push_back("codec");
        words.push_back("codecs");
        words.push_back("coded");
        words.push_back("codeless");
        words.push_back("code");
        words.push_back("code");

        std::pair<std::string, int> res = findMaxWord(words);
        std::cout << "Test 1 | Input: ";
        printWords(words);
        std::cout << "\nOutput: (\"" << res.first << "\", " << res.second
                  << ") | Expected: (\"code\", 3)\n\n";
        assert(res.first == "code" && res.second == 3);
    }

    // Test 2: Truong hop bien - danh sach rong va danh sach 1 phan tu
    {
        std::vector<std::string> emptyWords;
        std::pair<std::string, int> resEmpty = findMaxWord(emptyWords);
        std::cout << "Test 2a | Input: []\nOutput: (\"" << resEmpty.first << "\", "
                  << resEmpty.second << ") | Expected: (\"\", 0)\n";
        assert(resEmpty.first == "" && resEmpty.second == 0);

        std::vector<std::string> singleWord(1, "algorithm");
        std::pair<std::string, int> resSingle = findMaxWord(singleWord);
        std::cout << "Test 2b | Input: [\"algorithm\"]\nOutput: (\"" << resSingle.first
                  << "\", " << resSingle.second << ") | Expected: (\"algorithm\", 1)\n\n";
        assert(resSingle.first == "algorithm" && resSingle.second == 1);
    }

    // Test 3: Truong hop hoa tan suat (tie-breaking theo thu tu tu dien) va trung tien to
    {
        std::vector<std::string> words;
        words.push_back("ten");
        words.push_back("tea");
        words.push_back("ted");
        words.push_back("ten");
        words.push_back("ted");
        words.push_back("to");

        std::pair<std::string, int> res = findMaxWord(words);
        std::cout << "Test 3 | Input: ";
        printWords(words);
        std::cout << "\nOutput: (\"" << res.first << "\", " << res.second
                  << ") | Expected: (\"ted\", 2)\n\n";
        assert(res.first == "ted" && res.second == 2);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
