#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cassert>

struct ElementInfo {
    int value;
    int freq;
    int firstIndex;
};

// Sap xep mang theo tan suat giam dan, neu bang tan suat thi giu nguyen thu tu xuat hien dau tien
std::vector<int> sortByFrequencyAndIndex(const std::vector<int>& arr) {
    if (arr.empty()) {
        return std::vector<int>();
    }

    // Luu tan suat va chi so xuat hien dau tien cua moi gia tri
    std::unordered_map<int, std::pair<int, int> > stats;
    for (int i = 0; i < (int)arr.size(); ++i) {
        std::unordered_map<int, std::pair<int, int> >::iterator it = stats.find(arr[i]);
        if (it == stats.end()) {
            stats[arr[i]] = std::make_pair(1, i);
        } else {
            it->second.first += 1;
        }
    }

    std::vector<ElementInfo> items;
    items.reserve(stats.size());
    for (std::unordered_map<int, std::pair<int, int> >::const_iterator it = stats.begin(); it != stats.end(); ++it) {
        ElementInfo info;
        info.value = it->first;
        info.freq = it->second.first;
        info.firstIndex = it->second.second;
        items.push_back(info);
    }

    // Sap xep theo freq giam dan; neu freq bang nhau thi firstIndex tang dan
    std::sort(items.begin(), items.end(), [](const ElementInfo& a, const ElementInfo& b) {
        if (a.freq != b.freq) {
            return a.freq > b.freq;
        }
        return a.firstIndex < b.firstIndex;
    });

    // Tai tao mang ket qua theo thu tu da sap xep
    std::vector<int> result;
    result.reserve(arr.size());
    for (size_t i = 0; i < items.size(); ++i) {
        for (int c = 0; c < items[i].freq; ++c) {
            result.push_back(items[i].value);
        }
    }
    return result;
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> output = sortByFrequencyAndIndex(input);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
}

int main() {
    runTest(1, {3, 3, 1, 1, 1, 8, 3, 6, 8, 7, 8}, {3, 3, 3, 1, 1, 1, 8, 8, 8, 6, 7});
    runTest(2, {}, {});
    runTest(3, {5}, {5});
    runTest(4, {-2, 4, -2, 0, 4, 4, -5}, {4, 4, 4, -2, -2, 0, -5});

    std::cout << "All tests passed!\n";
    return 0;
}
