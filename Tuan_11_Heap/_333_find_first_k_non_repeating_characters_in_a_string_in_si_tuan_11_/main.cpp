#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// Tim K ky tu khong lap lai dau tien trong chuoi chi voi 1 lan duyet chuoi
std::vector<char> findFirstKNonRepeating(const std::string& s, int k) {
    std::vector<char> result;
    if (k <= 0 || s.empty()) {
        return result;
    }

    int count[256] = {0};
    size_t firstIndex[256] = {0};

    // Duyet chuoi s dung 1 lan duy nhat de dem tan suat va luu vi tri xuat hien dau tien
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(s[i]);
        if (count[ch] == 0) {
            firstIndex[ch] = i;
        }
        ++count[ch];
    }

    // Min-Heap sap xep cac ky tu co tan suat == 1 theo thu tu chi so xuat hien tang dan
    typedef std::pair<size_t, char> CharPos;
    std::priority_queue<CharPos, std::vector<CharPos>, std::greater<CharPos> > minHeap;

    for (int c = 0; c < 256; ++c) {
        if (count[c] == 1) {
            minHeap.push(std::make_pair(firstIndex[c], static_cast<char>(c)));
        }
    }

    // Lay toi da k ky tu khong lap lai dau tien
    while (!minHeap.empty() && static_cast<int>(result.size()) < k) {
        result.push_back(minHeap.top().second);
        minHeap.pop();
    }

    return result;
}

static void printChars(const std::vector<char>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "'" << v[i] << "'";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chuoi kinh dien voi K = 3
    {
        std::string s = "ABCDBAGHCHFAC";
        int k = 3;
        std::vector<char> expected{'D', 'G', 'F'};
        std::vector<char> output = findFirstKNonRepeating(s, k);

        std::cout << "Test 1\nInput: s = \"" << s << "\", k = " << k << "\nOutput: ";
        printChars(output);
        std::cout << "\nExpected: ";
        printChars(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Chuoi khong co ky tu khong lap lai va chuoi rong
    {
        std::string s = "aabbcc";
        int k = 2;
        std::vector<char> expected;
        std::vector<char> output = findFirstKNonRepeating(s, k);

        std::cout << "Test 2\nInput: s = \"" << s << "\", k = " << k << "\nOutput: ";
        printChars(output);
        std::cout << "\nExpected: ";
        printChars(expected);
        std::cout << "\n\n";
        assert(output == expected);

        assert(findFirstKNonRepeating("", 3).empty());
    }

    // Test 3: K lon hon so ky tu khong lap lai hien co, va chuoi tat ca phan biet
    {
        std::string s = "abacbd";
        int k = 5;
        std::vector<char> expected{'c', 'd'};
        std::vector<char> output = findFirstKNonRepeating(s, k);

        std::cout << "Test 3\nInput: s = \"" << s << "\", k = " << k << "\nOutput: ";
        printChars(output);
        std::cout << "\nExpected: ";
        printChars(expected);
        std::cout << "\n\n";
        assert(output == expected);

        std::vector<char> expectedAll{'a', 'l', 'g', 'o'};
        assert(findFirstKNonRepeating("algorithm", 4) == expectedAll);
        assert(findFirstKNonRepeating("algorithm", 0).empty());
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
