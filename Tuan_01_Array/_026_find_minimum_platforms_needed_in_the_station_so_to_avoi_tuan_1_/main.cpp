#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim so san ga toi thieu can thiet de khong chuyen tau nao bi tre
// Quy uoc: neu mot tau den cung thoi diem tau khac roi di (arrival <= departure), can san ga rieng
int findMinPlatforms(std::vector<int> arrivals, std::vector<int> departures) {
    assert(arrivals.size() == departures.size());
    int n = static_cast<int>(arrivals.size());
    if (n == 0) {
        return 0;
    }

    // Sap xep doc lap thoi gian den va thoi gian di
    std::sort(arrivals.begin(), arrivals.end());
    std::sort(departures.begin(), departures.end());

    int platformsNeeded = 0;
    int maxPlatforms = 0;
    int i = 0; // Con tro duyet mang arrivals
    int j = 0; // Con tro duyet mang departures

    // Duyet theo thu tu thoi gian nhu thao tac tron hai mang da sap xep
    while (i < n && j < n) {
        if (arrivals[i] <= departures[j]) {
            ++platformsNeeded;
            maxPlatforms = std::max(maxPlatforms, platformsNeeded);
            ++i;
        } else {
            --platformsNeeded;
            ++j;
        }
    }

    return maxPlatforms;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId,
             const std::vector<int>& arrivals,
             const std::vector<int>& departures,
             int expected) {
    int output = findMinPlatforms(arrivals, departures);
    std::cout << "Test " << testId << " | Arr: ";
    printArray(arrivals);
    std::cout << ", Dep: ";
    printArray(departures);
    std::cout << " | Output: " << output << " | Expected: " << expected << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Lich trinh tau kinh dien co chong cheo nhieu khung gio
    runTest(1,
            {900, 940, 950, 1100, 1500, 1800},
            {910, 1200, 1120, 1130, 1900, 2000},
            3);

    // Test 2: Cac tau khong chong cheo thoi gian
    runTest(2, {900, 1000, 1100}, {930, 1030, 1130}, 1);

    // Test 3: Truong hop bien (khong co tau, 1 tau, trung thoi diem den va di)
    runTest(3, {}, {}, 0);
    runTest(4, {830}, {915}, 1);
    runTest(5, {900, 1000}, {1000, 1100}, 2);

    // Test 6: Tat ca cac tau trung nhau cung luc va thu tu nhap chua sap xep
    runTest(6, {130, 100, 120, 110}, {200, 500, 300, 400}, 4);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
