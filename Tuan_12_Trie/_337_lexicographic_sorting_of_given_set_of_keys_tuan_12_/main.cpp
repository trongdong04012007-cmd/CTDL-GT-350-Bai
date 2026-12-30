#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct TrieNode {
    // Dung std::map de tu dong giu cac ky tu con theo thu tu tu dien tang dan
    std::map<char, TrieNode*> children;
    int wordCount;

    TrieNode() : wordCount(0) {}
};

class LexTrie {
private:
    TrieNode* root;

    void destroy(TrieNode* node) {
        if (node == nullptr) {
            return;
        }
        for (std::map<char, TrieNode*>::iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            destroy(it->second);
        }
        delete node;
    }

    void preorder(TrieNode* node, std::string& current, std::vector<std::string>& out) const {
        if (node == nullptr) {
            return;
        }
        for (int c = 0; c < node->wordCount; ++c) {
            out.push_back(current);
        }
        for (std::map<char, TrieNode*>::const_iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            current.push_back(it->first);
            preorder(it->second, current, out);
            current.pop_back();
        }
    }

public:
    LexTrie() : root(new TrieNode()) {}

    ~LexTrie() {
        destroy(root);
    }

    LexTrie(const LexTrie&) = delete;
    LexTrie& operator=(const LexTrie&) = delete;

    void insert(const std::string& key) {
        TrieNode* curr = root;
        for (size_t i = 0; i < key.size(); ++i) {
            char c = key[i];
            if (curr->children.find(c) == curr->children.end()) {
                curr->children[c] = new TrieNode();
            }
            curr = curr->children[c];
        }
        curr->wordCount += 1;
    }

    std::vector<std::string> getSortedKeys() const {
        std::vector<std::string> out;
        std::string current;
        preorder(root, current, out);
        return out;
    }
};

std::vector<std::string> lexicographicSort(const std::vector<std::string>& keys) {
    LexTrie trie;
    for (size_t i = 0; i < keys.size(); ++i) {
        trie.insert(keys[i]);
    }
    return trie.getSortedKeys();
}

void printStrings(const std::vector<std::string>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "\"" << v[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Tap tu co ban gom ca tu tien to nhau
    {
        std::vector<std::string> keys = {
            "lexicographic", "sorting", "of", "a", "set", "of", "keys",
            "can", "be", "accomplished", "with", "a", "simple", "trie"
        };
        std::vector<std::string> output = lexicographicSort(keys);
        std::vector<std::string> expected = {
            "a", "a", "accomplished", "be", "can", "keys", "lexicographic",
            "of", "of", "set", "simple", "sorting", "trie", "with"
        };

        std::cout << "Test 1:\n  Output: ";
        printStrings(output);
        std::cout << "\n  Expected: ";
        printStrings(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Cac chuoi co chung tien to va do dai khac nhau
    {
        std::vector<std::string> keys = {"apple", "app", "apricot", "a", "apply", "app"};
        std::vector<std::string> output = lexicographicSort(keys);
        std::vector<std::string> expected = {"a", "app", "app", "apple", "apply", "apricot"};

        std::cout << "Test 2:\n  Output: ";
        printStrings(output);
        std::cout << "\n  Expected: ";
        printStrings(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien - rong, 1 phan tu, chuoi rong xen ke
    {
        std::vector<std::string> emptyKeys;
        std::vector<std::string> singleKey = {"only"};
        std::vector<std::string> withEmptyStr = {"b", "", "a", ""};

        std::vector<std::string> outEmpty = lexicographicSort(emptyKeys);
        std::vector<std::string> outSingle = lexicographicSort(singleKey);
        std::vector<std::string> outWithEmptyStr = lexicographicSort(withEmptyStr);
        std::vector<std::string> expWithEmptyStr = {"", "", "a", "b"};

        std::cout << "Test 3:\n  Output 3a (empty): ";
        printStrings(outEmpty);
        std::cout << "\n  Output 3b (single): ";
        printStrings(outSingle);
        std::cout << "\n  Output 3c (with empty strings): ";
        printStrings(outWithEmptyStr);
        std::cout << "\n";

        assert(outEmpty.empty());
        assert(outSingle == singleKey);
        assert(outWithEmptyStr == expWithEmptyStr);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
