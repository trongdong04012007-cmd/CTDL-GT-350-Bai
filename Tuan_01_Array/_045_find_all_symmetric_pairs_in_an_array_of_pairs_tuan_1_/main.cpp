#include <cassert>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

typedef std::pair<int, int> IntPair;
typedef std::pair<IntPair, IntPair> SymmetricMatch;

struct PairHash {
    std::size_t operator()(const IntPair& p) const {
        std::size_t h1 = std::hash<int>()(p.first);
        std::size_t h2 = std::hash<int>()(p.second);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

// Tim tat ca cac cap doi xung (x, y) va (y, x) trong mang cac cap
std::vector<SymmetricMatch> findSymmetricPairs(const std::vector<IntPair>& pairs) {
    std::vector<SymmetricMatch> result;
    std::unordered_map<IntPair, int, PairHash> seenCount;
    seenCount.reserve(pairs.size());

    for (std::size_t i = 0; i < pairs.size(); ++i) {
        IntPair cur = pairs[i];
        IntPair rev(cur.second, cur.first);

        std::unordered_map<IntPair, int, PairHash>::iterator it = seenCount.find(rev);
        if (it != seenCount.end() && it->second > 0) {
            // Tim thay cap doi xung da xuat hien truoc do
            result.push_back(SymmetricMatch(rev, cur));
            --(it->second);
        } else {
            ++seenCount[cur];
        }
    }

    return result;
}

void printPair(const IntPair& p) {
    std::cout << "(" << p.first << ", " << p.second << ")";
}

void printInput(const std::vector<IntPair>& pairs) {
    std::cout << "[";
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        printPair(pairs[i]);
        if (i + 1 < pairs.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void printOutput(const std::vector<SymmetricMatch>& matches) {
    std::cout << "[";
    for (std::size_t i = 0; i < matches.size(); ++i) {
        std::cout << "{";
        printPair(matches[i].first);
        std::cout << " | ";
        printPair(matches[i].second);
        std::cout << "}";
        if (i + 1 < matches.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<IntPair>& pairs, const std::vector<SymmetricMatch>& expected) {
    std::vector<SymmetricMatch> output = findSymmetricPairs(pairs);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printInput(pairs);
    std::cout << "\n";
    std::cout << "  Output  : ";
    printOutput(output);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printOutput(expected);
    std::cout << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban co nhieu cap doi xung
    runTest(1,
            {{3, 4}, {1, 2}, {5, 2}, {7, 10}, {4, 3}, {2, 5}},
            {{{3, 4}, {4, 3}}, {{5, 2}, {2, 5}}});

    // Test 2: Truong hop khong co cap doi xung nao
    runTest(2, {{1, 2}, {2, 3}, {3, 4}}, {});

    // Test 3: Truong hop dac biet co so am, nhieu cap chung phan tu dau, va cap (a, a)
    runTest(3,
            {{-1, 5}, {-1, 6}, {0, 0}, {5, -1}, {0, 0}, {7, 7}},
            {{{-1, 5}, {5, -1}}, {{0, 0}, {0, 0}}});

    // Test 4: Truong hop bien mang rong
    runTest(4, {}, {});

    std::cout << "All tests passed!\n";
    return 0;
}
