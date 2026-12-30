#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>

struct TrieNode {
    // Chi cap phat cac nhanh ky tu thuc su xuat hien -> tiet kiem bo nho
    std::unordered_map<char, TrieNode*> children;
    bool isEnd;

    TrieNode() : isEnd(false) {}
};

class MemoryEfficientTrie {
private:
    TrieNode* root;
    int nodeCount;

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

    // Tra ve true neu nut hien tai can duoc nut cha xoa khoi map
    bool removeHelper(TrieNode* node, const std::string& word, size_t depth, bool& removed) {
        if (depth == word.size()) {
            if (!node->isEnd) {
                return false;
            }
            node->isEnd = false;
            removed = true;
            return (node != root) && node->children.empty();
        }

        char c = word[depth];
        std::unordered_map<char, TrieNode*>::iterator it = node->children.find(c);
        if (it == node->children.end()) {
            return false;
        }

        bool shouldDeleteChild = removeHelper(it->second, word, depth + 1, removed);
        if (shouldDeleteChild) {
            delete it->second;
            node->children.erase(it);
            --nodeCount;
            return (node != root) && !node->isEnd && node->children.empty();
        }
        return false;
    }

public:
    MemoryEfficientTrie() : root(new TrieNode()), nodeCount(1) {}

    ~MemoryEfficientTrie() {
        destroy(root);
    }

    MemoryEfficientTrie(const MemoryEfficientTrie&) = delete;
    MemoryEfficientTrie& operator=(const MemoryEfficientTrie&) = delete;

    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = word[i];
            if (curr->children.find(c) == curr->children.end()) {
                curr->children[c] = new TrieNode();
                ++nodeCount;
            }
            curr = curr->children[c];
        }
        curr->isEnd = true;
    }

    bool search(const std::string& word) const {
        const TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            std::unordered_map<char, TrieNode*>::const_iterator it = curr->children.find(word[i]);
            if (it == curr->children.end()) {
                return false;
            }
            curr = it->second;
        }
        return curr->isEnd;
    }

    bool startsWith(const std::string& prefix) const {
        const TrieNode* curr = root;
        for (size_t i = 0; i < prefix.size(); ++i) {
            std::unordered_map<char, TrieNode*>::const_iterator it = curr->children.find(prefix[i]);
            if (it == curr->children.end()) {
                return false;
            }
            curr = it->second;
        }
        return true;
    }

    bool remove(const std::string& word) {
        bool removed = false;
        removeHelper(root, word, 0, removed);
        return removed;
    }

    int getNodeCount() const {
        return nodeCount;
    }
};

int main() {
    // Test 1: Insert, Search, StartsWith voi cac tu chung tien to
    {
        MemoryEfficientTrie trie;
        trie.insert("techie");
        trie.insert("tech");
        trie.insert("technology");
        trie.insert("tea");

        bool s1 = trie.search("tech");
        bool s2 = trie.search("techie");
        bool s3 = trie.search("techno");
        bool p1 = trie.startsWith("techno");
        int nodes = trie.getNodeCount();

        std::cout << "Test 1:\n";
        std::cout << "  search(\"tech\")=" << s1 << ", search(\"techie\")=" << s2
                  << ", search(\"techno\")=" << s3 << ", startsWith(\"techno\")=" << p1
                  << ", nodeCount=" << nodes << "\n";

        assert(s1 == true);
        assert(s2 == true);
        assert(s3 == false);
        assert(p1 == true);
        assert(nodes == 14);
    }

    // Test 2: Delete va kiem tra thu hoi bo nho nut du thua
    {
        MemoryEfficientTrie trie;
        trie.insert("tech");
        trie.insert("technology");
        int nodesBefore = trie.getNodeCount(); // root + 10 = 11

        bool delTech = trie.remove("tech");
        int nodesAfterTech = trie.getNodeCount(); // van giu duong dan "technology" -> 11
        bool hasTechAfter = trie.search("tech");
        bool hasTechnologyAfter = trie.search("technology");

        bool delTechnology = trie.remove("technology");
        int nodesAfterAll = trie.getNodeCount(); // chi con root -> 1
        bool hasTechnologyAfterAll = trie.search("technology");

        std::cout << "Test 2:\n";
        std::cout << "  nodesBefore=" << nodesBefore
                  << ", remove(\"tech\")=" << delTech << " -> nodes=" << nodesAfterTech
                  << ", search(\"technology\")=" << hasTechnologyAfter
                  << ", remove(\"technology\")=" << delTechnology << " -> nodes=" << nodesAfterAll << "\n";

        assert(nodesBefore == 11);
        assert(delTech == true);
        assert(nodesAfterTech == 11);
        assert(hasTechAfter == false);
        assert(hasTechnologyAfter == true);
        assert(delTechnology == true);
        assert(nodesAfterAll == 1);
        assert(hasTechnologyAfterAll == false);
    }

    // Test 3: Ho tro ky tu bat ky (hoa, so, ky hieu) va chuoi rong
    {
        MemoryEfficientTrie trie;
        trie.insert("");
        trie.insert("C++11");
        trie.insert("C++14");

        bool hasEmpty = trie.search("");
        bool hasCpp11 = trie.search("C++11");
        bool hasCpp17 = trie.search("C++17");
        bool delMissing = trie.remove("C++");
        bool delCpp11 = trie.remove("C++11");

        std::cout << "Test 3:\n";
        std::cout << "  search(\"\")=" << hasEmpty << ", search(\"C++11\")=" << hasCpp11
                  << ", search(\"C++17\")=" << hasCpp17 << ", remove(\"C++\")=" << delMissing
                  << ", remove(\"C++11\")=" << delCpp11 << ", search(\"C++14\")=" << trie.search("C++14") << "\n";

        assert(hasEmpty == true);
        assert(hasCpp11 == true);
        assert(hasCpp17 == false);
        assert(delMissing == false);
        assert(delCpp11 == true);
        assert(trie.search("C++11") == false);
        assert(trie.search("C++14") == true);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
