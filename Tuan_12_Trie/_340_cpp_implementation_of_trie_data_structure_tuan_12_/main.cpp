#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ho tro toan bo bang ma ASCII co ban (0..127)
static const int CHAR_SIZE = 128;

class Trie {
private:
    struct Node {
        bool isLeaf;
        Node* character[CHAR_SIZE];

        Node() : isLeaf(false) {
            for (int i = 0; i < CHAR_SIZE; ++i) {
                character[i] = nullptr;
            }
        }
    };

    Node* root;

    void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        for (int i = 0; i < CHAR_SIZE; ++i) {
            destroy(node->character[i]);
        }
        delete node;
    }

    bool haveChildren(const Node* curr) const {
        for (int i = 0; i < CHAR_SIZE; ++i) {
            if (curr->character[i] != nullptr) {
                return true;
            }
        }
        return false;
    }

    bool deletion(Node*& curr, const std::string& key, size_t idx) {
        if (curr == nullptr) {
            return false;
        }

        if (idx < key.size()) {
            unsigned char ch = static_cast<unsigned char>(key[idx]);
            if (ch >= CHAR_SIZE) {
                return false;
            }
            if (curr->character[ch] != nullptr &&
                deletion(curr->character[ch], key, idx + 1) &&
                curr != root &&
                !curr->isLeaf) {
                if (!haveChildren(curr)) {
                    delete curr;
                    curr = nullptr;
                    return true;
                }
            }
            return false;
        }

        if (curr->isLeaf) {
            curr->isLeaf = false;
            if (curr != root && !haveChildren(curr)) {
                delete curr;
                curr = nullptr;
                return true;
            }
        }
        return false;
    }

    void collectWords(const Node* node, std::string& current, std::vector<std::string>& out) const {
        if (node == nullptr) {
            return;
        }
        if (node->isLeaf) {
            out.push_back(current);
        }
        for (int i = 0; i < CHAR_SIZE; ++i) {
            if (node->character[i] != nullptr) {
                current.push_back(static_cast<char>(i));
                collectWords(node->character[i], current, out);
                current.pop_back();
            }
        }
    }

public:
    Trie() : root(new Node()) {}

    ~Trie() {
        destroy(root);
    }

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(const std::string& key) {
        Node* curr = root;
        for (size_t i = 0; i < key.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(key[i]);
            if (ch >= CHAR_SIZE) {
                return;
            }
            if (curr->character[ch] == nullptr) {
                curr->character[ch] = new Node();
            }
            curr = curr->character[ch];
        }
        curr->isLeaf = true;
    }

    bool search(const std::string& key) const {
        const Node* curr = root;
        for (size_t i = 0; i < key.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(key[i]);
            if (ch >= CHAR_SIZE || curr->character[ch] == nullptr) {
                return false;
            }
            curr = curr->character[ch];
        }
        return curr->isLeaf;
    }

    bool startsWith(const std::string& prefix) const {
        const Node* curr = root;
        for (size_t i = 0; i < prefix.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(prefix[i]);
            if (ch >= CHAR_SIZE || curr->character[ch] == nullptr) {
                return false;
            }
            curr = curr->character[ch];
        }
        return true;
    }

    void remove(const std::string& key) {
        deletion(root, key, 0);
    }

    std::vector<std::string> wordsWithPrefix(const std::string& prefix) const {
        std::vector<std::string> out;
        const Node* curr = root;
        for (size_t i = 0; i < prefix.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(prefix[i]);
            if (ch >= CHAR_SIZE || curr->character[ch] == nullptr) {
                return out;
            }
            curr = curr->character[ch];
        }
        std::string buf = prefix;
        collectWords(curr, buf, out);
        return out;
    }

    void clear() {
        destroy(root);
        root = new Node();
    }
};

int main() {
    // Test 1: Cac thao tac co ban Insert, Search, StartsWith voi ASCII
    {
        Trie trie;
        trie.insert("hello");
        trie.insert("helloworld");
        trie.insert("Hi!");

        bool s1 = trie.search("hello");
        bool s2 = trie.search("helloworld");
        bool s3 = trie.search("hell");
        bool s4 = trie.search("Hi!");
        bool p1 = trie.startsWith("hel");

        std::cout << "Test 1:\n";
        std::cout << "  search(\"hello\")=" << s1 << ", search(\"helloworld\")=" << s2
                  << ", search(\"hell\")=" << s3 << ", search(\"Hi!\")=" << s4
                  << ", startsWith(\"hel\")=" << p1 << "\n";

        assert(s1 == true);
        assert(s2 == true);
        assert(s3 == false);
        assert(s4 == true);
        assert(p1 == true);
    }

    // Test 2: Xoa tu va liet ke theo tien to (autocomplete)
    {
        Trie trie;
        trie.insert("hello");
        trie.insert("hell");
        trie.insert("help");
        trie.insert("helloworld");

        std::vector<std::string> before = trie.wordsWithPrefix("hel");
        std::vector<std::string> expBefore = {"hell", "hello", "helloworld", "help"};

        trie.remove("hello");
        std::vector<std::string> after = trie.wordsWithPrefix("hel");
        std::vector<std::string> expAfter = {"hell", "helloworld", "help"};

        std::cout << "Test 2:\n";
        std::cout << "  wordsWithPrefix(\"hel\") before remove(\"hello\"): count=" << before.size() << "\n";
        std::cout << "  wordsWithPrefix(\"hel\") after remove(\"hello\"): count=" << after.size()
                  << ", search(\"hello\")=" << trie.search("hello") << "\n";

        assert(before == expBefore);
        assert(after == expAfter);
        assert(trie.search("hello") == false);
        assert(trie.search("helloworld") == true);
    }

    // Test 3: Truong hop bien - Trie rong, clear(), chuoi rong ""
    {
        Trie trie;
        assert(trie.search("anything") == false);

        trie.insert("");
        trie.insert("data");
        assert(trie.search("") == true);
        assert(trie.search("data") == true);

        trie.clear();
        assert(trie.search("") == false);
        assert(trie.search("data") == false);
        assert(trie.wordsWithPrefix("").empty());

        std::cout << "Test 3:\n";
        std::cout << "  empty trie & clear() verified -> search(\"data\") after clear = 0\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}
