#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

struct TrieNode {
    // Dung map de luu cac con theo thu tu tu dien tang dan
    std::map<char, TrieNode*> children;
    int frequency;

    TrieNode() : frequency(0) {}
};

class WordFrequencyTrie {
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

    struct WordFreq {
        std::string word;
        int freq;
    };

    // Min-Heap: giu lai k tu co tan suat cao nhat; neu hoa tan suat, uu tien tu nho hon theo thu tu tu dien
    struct MinHeapCompare {
        bool operator()(const WordFreq& a, const WordFreq& b) const {
            if (a.freq != b.freq) {
                return a.freq > b.freq;
            }
            return a.word < b.word;
        }
    };

    typedef std::priority_queue<WordFreq, std::vector<WordFreq>, MinHeapCompare> MinHeap;

    void collectDfs(TrieNode* node, std::string& current, int k, MinHeap& minHeap) const {
        if (node == nullptr) {
            return;
        }
        if (node->frequency > 0) {
            WordFreq item;
            item.word = current;
            item.freq = node->frequency;
            if (static_cast<int>(minHeap.size()) < k) {
                minHeap.push(item);
            } else {
                const WordFreq& top = minHeap.top();
                // Thay the dinh heap neu item co tan suat cao hon hoac thu tu tu dien nho hon khi hoa
                if (item.freq > top.freq || (item.freq == top.freq && item.word < top.word)) {
                    minHeap.pop();
                    minHeap.push(item);
                }
            }
        }
        for (std::map<char, TrieNode*>::const_iterator it = node->children.begin();
             it != node->children.end(); ++it) {
            current.push_back(it->first);
            collectDfs(it->second, current, k, minHeap);
            current.pop_back();
        }
    }

public:
    WordFrequencyTrie() : root(new TrieNode()) {}

    ~WordFrequencyTrie() {
        destroy(root);
    }

    WordFrequencyTrie(const WordFrequencyTrie&) = delete;
    WordFrequencyTrie& operator=(const WordFrequencyTrie&) = delete;

    void insert(const std::string& word) {
        TrieNode* curr = root;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = word[i];
            if (curr->children.find(c) == curr->children.end()) {
                curr->children[c] = new TrieNode();
            }
            curr = curr->children[c];
        }
        curr->frequency += 1;
    }

    std::vector<std::pair<std::string, int> > getTopK(int k) const {
        std::vector<std::pair<std::string, int> > result;
        if (k <= 0) {
            return result;
        }

        MinHeap minHeap;
        std::string current;
        collectDfs(root, current, k, minHeap);

        while (!minHeap.empty()) {
            WordFreq wf = minHeap.top();
            minHeap.pop();
            result.push_back(std::make_pair(wf.word, wf.freq));
        }
        // Dao nguoc de co thu tu tan suat giam dan, cung tan suat thi tu dien tang dan
        std::reverse(result.begin(), result.end());
        return result;
    }
};

std::vector<std::pair<std::string, int> > findTopKWords(const std::vector<std::string>& words, int k) {
    WordFrequencyTrie trie;
    for (size_t i = 0; i < words.size(); ++i) {
        trie.insert(words[i]);
    }
    return trie.getTopK(k);
}

void printResult(const std::vector<std::pair<std::string, int> >& res) {
    std::cout << "[";
    for (size_t i = 0; i < res.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "(" << res[i].first << ": " << res[i].second << ")";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Tap du lieu co ban voi nhieu tu lap lai
    {
        std::vector<std::string> words = {
            "code", "coder", "coding", "codable", "codec", "codecs", "coding",
            "codable", "code", "coding", "code", "coding", "code"
        };
        int k = 3;
        std::vector<std::pair<std::string, int> > output = findTopKWords(words, k);
        std::vector<std::pair<std::string, int> > expected = {
            std::make_pair("code", 4),
            std::make_pair("coding", 4),
            std::make_pair("codable", 2)
        };
        std::cout << "Test 1:\n  Input: 13 words, k = 3\n  Output: ";
        printResult(output);
        std::cout << "\n  Expected: ";
        printResult(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Hoa tan suat -> pha vo hoa theo thu tu tu dien
    {
        std::vector<std::string> words = {"banana", "apple", "cherry", "date", "apple", "banana"};
        int k = 3;
        std::vector<std::pair<std::string, int> > output = findTopKWords(words, k);
        std::vector<std::pair<std::string, int> > expected = {
            std::make_pair("apple", 2),
            std::make_pair("banana", 2),
            std::make_pair("cherry", 1)
        };
        std::cout << "Test 2:\n  Input: 6 words, k = 3\n  Output: ";
        printResult(output);
        std::cout << "\n  Expected: ";
        printResult(expected);
        std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien - danh sach rong, k = 0, k lon hon so tu phan biet
    {
        std::vector<std::string> emptyWords;
        std::vector<std::string> smallWords = {"trie", "heap", "trie"};
        std::vector<std::pair<std::string, int> > outEmpty = findTopKWords(emptyWords, 2);
        std::vector<std::pair<std::string, int> > outZeroK = findTopKWords(smallWords, 0);
        std::vector<std::pair<std::string, int> > outLargeK = findTopKWords(smallWords, 10);
        std::vector<std::pair<std::string, int> > expLargeK = {
            std::make_pair("trie", 2),
            std::make_pair("heap", 1)
        };

        std::cout << "Test 3:\n  Output 3a (empty): size = " << outEmpty.size() << ", Expected: 0\n";
        std::cout << "  Output 3b (k=0): size = " << outZeroK.size() << ", Expected: 0\n";
        std::cout << "  Output 3c (k=10): ";
        printResult(outLargeK);
        std::cout << "\n  Expected 3c: ";
        printResult(expLargeK);
        std::cout << "\n";

        assert(outEmpty.empty());
        assert(outZeroK.empty());
        assert(outLargeK == expLargeK);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
