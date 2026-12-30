#include <cassert>
#include <iostream>
#include <vector>

struct BinaryTrieNode {
    BinaryTrieNode* children[2];
    bool isEnd;

    BinaryTrieNode() : isEnd(false) {
        children[0] = nullptr;
        children[1] = nullptr;
    }
};

class BinaryTrie {
private:
    BinaryTrieNode* root;

    void destroy(BinaryTrieNode* node) {
        if (node == nullptr) {
            return;
        }
        destroy(node->children[0]);
        destroy(node->children[1]);
        delete node;
    }

public:
    BinaryTrie() : root(new BinaryTrieNode()) {}

    ~BinaryTrie() {
        destroy(root);
    }

    BinaryTrie(const BinaryTrie&) = delete;
    BinaryTrie& operator=(const BinaryTrie&) = delete;

    // Chen mot hang nhi phan vao Trie; tra ve false neu hang da ton tai (trung lap)
    bool insertRow(const std::vector<int>& row) {
        BinaryTrieNode* curr = root;
        for (size_t i = 0; i < row.size(); ++i) {
            int bit = (row[i] != 0) ? 1 : 0;
            if (curr->children[bit] == nullptr) {
                curr->children[bit] = new BinaryTrieNode();
            }
            curr = curr->children[bit];
        }
        if (curr->isEnd) {
            return false;
        }
        curr->isEnd = true;
        return true;
    }
};

// Tra ve danh sach chi so (0-based) cac hang trung lap trong ma tran nhi phan
std::vector<int> findDuplicateRows(const std::vector<std::vector<int> >& matrix) {
    std::vector<int> duplicates;
    if (matrix.empty()) {
        return duplicates;
    }

    BinaryTrie trie;
    for (int r = 0; r < static_cast<int>(matrix.size()); ++r) {
        if (!trie.insertRow(matrix[r])) {
            duplicates.push_back(r);
        }
    }
    return duplicates;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran nhi phan co nhieu hang trung lap
    {
        std::vector<std::vector<int> > mat = {
            {1, 0, 0, 1, 0},
            {0, 1, 1, 0, 0},
            {1, 0, 0, 1, 0},
            {0, 0, 1, 1, 0},
            {0, 1, 1, 0, 0}
        };
        std::vector<int> output = findDuplicateRows(mat);
        std::vector<int> expected = {2, 4};

        std::cout << "Test 1:\n  Input: 5x5 binary matrix\n  Output (0-based): ";
        printVector(output);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Khong co hang nao trung lap
    {
        std::vector<std::vector<int> > mat = {
            {0, 0, 0},
            {0, 0, 1},
            {0, 1, 0},
            {1, 0, 0}
        };
        std::vector<int> output = findDuplicateRows(mat);
        std::vector<int> expected;

        std::cout << "Test 2:\n  Input: 4x3 distinct rows\n  Output: ";
        printVector(output);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien - ma tran rong, 1 hang, tat ca hang giong nhau
    {
        std::vector<std::vector<int> > emptyMat;
        std::vector<std::vector<int> > singleRow = {{1, 0, 1}};
        std::vector<std::vector<int> > allSame = {
            {1, 1},
            {1, 1},
            {1, 1},
            {1, 1}
        };

        std::vector<int> outEmpty = findDuplicateRows(emptyMat);
        std::vector<int> outSingle = findDuplicateRows(singleRow);
        std::vector<int> outAllSame = findDuplicateRows(allSame);
        std::vector<int> expAllSame = {1, 2, 3};

        std::cout << "Test 3:\n  Output 3a (empty): ";
        printVector(outEmpty);
        std::cout << ", Expected: []\n  Output 3b (1 row): ";
        printVector(outSingle);
        std::cout << ", Expected: []\n  Output 3c (all same): ";
        printVector(outAllSame);
        std::cout << ", Expected: ";
        printVector(expAllSame);
        std::cout << "\n";

        assert(outEmpty.empty());
        assert(outSingle.empty());
        assert(outAllSame == expAllSame);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
