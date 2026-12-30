#include <cassert>
#include <iostream>
#include <string>

static const int ALPHABET_SIZE = 26;

struct TrieNode {
    TrieNode* children[ALPHABET_SIZE];
    bool isEnd;

    TrieNode() : isEnd(false) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            children[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;

    void destroy(TrieNode* node) {
        if (node == nullptr) {
            return;
        }
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            destroy(node->children[i]);
        }
        delete node;
    }

    bool hasChildren(const TrieNode* node) const {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                return true;
            }
        }
        return false;
    }

    // De quy xoa tu khoi Trie va giai phong cac nut du thua khong con su dung
    bool removeHelper(TrieNode*& node, const std::string& word, size_t depth, bool& removed) {
        if (node == nullptr) {
            return false;
        }

        if (depth == word.size()) {
            if (!node->isEnd) {
                return false;
            }
            node->isEnd = false;
            removed = true;
            // Chi xoa nut neu khong phai root va khong co con nao
            if (node != root && !hasChildren(node)) {
                delete node;
                node = nullptr;
                return true;
            }
            return false;
        }

        char c = word[depth];
        if (c < 'a' || c > 'z') {
            return false;
        }
        int idx = c - 'a';
        if (removeHelper(node->children[idx], word, depth + 1, removed)) {
            if (node != root && !node->isEnd && !hasChildren(node)) {
                delete node;
                node = nullptr;
                return true;
            }
        }
        return false;
    }

public:
    Trie() : root(new TrieNode()) {}

    ~Trie() {
        destroy(root);
    }

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = word[i];
            if (c < 'a' || c > 'z') {
                return;
            }
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
        curr->isEnd = true;
    }

    bool search(const std::string& word) const {
        const TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = word[i];
            if (c < 'a' || c > 'z') {
                return false;
            }
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                return false;
            }
            curr = curr->children[idx];
        }
        return curr->isEnd;
    }

    bool startsWith(const std::string& prefix) const {
        const TrieNode* curr = root;
        for (size_t i = 0; i < prefix.size(); ++i) {
            char c = prefix[i];
            if (c < 'a' || c > 'z') {
                return false;
            }
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                return false;
            }
            curr = curr->children[idx];
        }
        return true;
    }

    bool remove(const std::string& word) {
        bool removed = false;
        removeHelper(root, word, 0, removed);
        return removed;
    }
};

int main() {
    // Test 1: Insert va Search cac tu co chung tien to
    {
        Trie trie;
        trie.insert("hello");
        trie.insert("hell");
        trie.insert("heaven");
        trie.insert("heavy");

        bool s1 = trie.search("hello");
        bool s2 = trie.search("hell");
        bool s3 = trie.search("hel");
        bool p1 = trie.startsWith("hea");
        bool s4 = trie.search("world");

        std::cout << "Test 1:\n";
        std::cout << "  search(\"hello\")=" << s1 << " (Expected 1), "
                  << "search(\"hell\")=" << s2 << " (Expected 1), "
                  << "search(\"hel\")=" << s3 << " (Expected 0), "
                  << "startsWith(\"hea\")=" << p1 << " (Expected 1), "
                  << "search(\"world\")=" << s4 << " (Expected 0)\n";

        assert(s1 == true);
        assert(s2 == true);
        assert(s3 == false);
        assert(p1 == true);
        assert(s4 == false);
    }

    // Test 2: Delete tu la tien to va delete tu dai hon
    {
        Trie trie;
        trie.insert("hello");
        trie.insert("hell");
        trie.insert("heaven");

        bool delHell = trie.remove("hell");
        bool hasHellAfter = trie.search("hell");
        bool hasHelloAfter = trie.search("hello");

        bool delHello = trie.remove("hello");
        bool hasHelloAfter2 = trie.search("hello");
        bool hasPrefixHel = trie.startsWith("hel");
        bool hasHeaven = trie.search("heaven");

        std::cout << "Test 2:\n";
        std::cout << "  remove(\"hell\")=" << delHell << ", search(\"hell\")=" << hasHellAfter
                  << ", search(\"hello\")=" << hasHelloAfter << "\n";
        std::cout << "  remove(\"hello\")=" << delHello << ", search(\"hello\")=" << hasHelloAfter2
                  << ", startsWith(\"hel\")=" << hasPrefixHel
                  << ", search(\"heaven\")=" << hasHeaven << "\n";

        assert(delHell == true);
        assert(hasHellAfter == false);
        assert(hasHelloAfter == true);
        assert(delHello == true);
        assert(hasHelloAfter2 == false);
        assert(hasPrefixHel == false);
        assert(hasHeaven == true);
    }

    // Test 3: Truong hop bien - chuoi rong, xoa tu khong ton tai, chen trung lap
    {
        Trie trie;
        trie.insert("");
        trie.insert("abc");
        trie.insert("abc");

        bool hasEmpty = trie.search("");
        bool delMissing = trie.remove("ab");
        bool delEmpty = trie.remove("");
        bool hasEmptyAfter = trie.search("");
        bool hasAbc = trie.search("abc");
        bool delAbc = trie.remove("abc");
        bool delAbcAgain = trie.remove("abc");

        std::cout << "Test 3:\n";
        std::cout << "  search(\"\")=" << hasEmpty << ", remove(\"ab\")=" << delMissing
                  << ", remove(\"\")=" << delEmpty << ", search(\"\") after=" << hasEmptyAfter
                  << ", remove(\"abc\")=" << delAbc << ", remove(\"abc\") again=" << delAbcAgain << "\n";

        assert(hasEmpty == true);
        assert(delMissing == false);
        assert(delEmpty == true);
        assert(hasEmptyAfter == false);
        assert(hasAbc == true);
        assert(delAbc == true);
        assert(delAbcAgain == false);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
