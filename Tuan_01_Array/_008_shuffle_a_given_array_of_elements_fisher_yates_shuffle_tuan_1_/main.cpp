#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <utility>
#include <vector>

// Xao tron mang tai cho bang thuat toan Fisher-Yates (Knuth shuffle).
void fisherYatesShuffle(std::vector<int>& nums, std::mt19937& rng) {
    int n = static_cast<int>(nums.size());
    // Duyet nguoc tu phan tu cuoi ve vi tri 1
    for (int i = n - 1; i >= 1; --i) {
        // Chon ngau nhien chi so j trong doan [0, i] voi xac suat deu
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        std::swap(nums[i], nums[j]);
    }
}

bool isSameMultiset(std::vector<int> a, std::vector<int> b) {
    if (a.size() != b.size()) {
        return false;
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runPermutationTest(int test_id, const std::vector<int>& original, std::mt19937& rng) {
    std::vector<int> shuffled = original;
    fisherYatesShuffle(shuffled, rng);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: ";
    printVector(original);
    std::cout << "\n";
    std::cout << "  Output: ";
    printVector(shuffled);
    std::cout << "\n";
    std::cout << "  Expected: valid permutation of input (same size & multiset)\n";

    assert(isSameMultiset(original, shuffled));
}

int main() {
    std::mt19937 rng(42);

    // Test 1: Mang tang dan co ban
    std::vector<int> t1 = {1, 2, 3, 4, 5, 6};
    runPermutationTest(1, t1, rng);

    // Test 2: Mang rong va mang 1 phan tu
    std::vector<int> t2_empty;
    runPermutationTest(2, t2_empty, rng);

    std::vector<int> t3_single = {99};
    runPermutationTest(3, t3_single, rng);

    // Test 4: Mang co phan tu trung lap va so am
    std::vector<int> t4 = {-5, 2, -5, 7, 2, 0};
    runPermutationTest(4, t4, rng);

    // Test 5: Kiem tra tinh phan phoi deu (uniformity) tren 6000 lan thu voi mang {1, 2, 3}
    std::vector<int> base = {1, 2, 3};
    std::map<std::vector<int>, int> freq;
    const int trials = 6000;
    for (int k = 0; k < trials; ++k) {
        std::vector<int> copy = base;
        fisherYatesShuffle(copy, rng);
        freq[copy]++;
    }
    std::cout << "Test 5 (Uniformity over 6000 trials on [1, 2, 3]):\n";
    std::cout << "  Output: distinct permutations = " << freq.size() << "\n";
    std::cout << "  Expected: 6 permutations, each ~1000 occurrences (within [800, 1200])\n";
    assert(freq.size() == 6);
    for (std::map<std::vector<int>, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        assert(it->second > 800 && it->second < 1200);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
