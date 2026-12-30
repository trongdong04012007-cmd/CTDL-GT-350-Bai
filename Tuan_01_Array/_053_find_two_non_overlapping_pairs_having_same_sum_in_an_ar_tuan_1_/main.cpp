#include <iostream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <cassert>

// Struct luu ket qua hai cap chi so khong giao nhau
struct NonOverlappingPairs {
    int i1, j1;
    int i2, j2;
    long long sum;
};

// Tim hai cap phan tu co cung tong va khong trung chi so trong mang
bool findTwoNonOverlappingPairs(const std::vector<int>& arr, NonOverlappingPairs& out) {
    int n = static_cast<int>(arr.size());
    if (n < 4) {
        return false;
    }

    // Bang bam luu cap chi so dau tien ung voi moi gia tri tong
    std::unordered_map<long long, std::pair<int, int> > sumMap;

    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long long s = static_cast<long long>(arr[i]) + static_cast<long long>(arr[j]);

            std::unordered_map<long long, std::pair<int, int> >::const_iterator it = sumMap.find(s);
            if (it == sumMap.end()) {
                // Luu lai cap chi so dau tien co tong s
                sumMap[s] = std::make_pair(i, j);
            } else {
                int x = it->second.first;
                int y = it->second.second;
                // Kiem tra 4 chi so doi mot khac nhau (khong giao nhau)
                if (x != i && x != j && y != i && y != j) {
                    out.i1 = x;
                    out.j1 = y;
                    out.i2 = i;
                    out.j2 = j;
                    out.sum = s;
                    return true;
                }
            }
        }
    }
    return false;
}

static void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << arr[i];
    }
    std::cout << "]";
}

static bool verifyResult(const std::vector<int>& arr, const NonOverlappingPairs& res) {
    if (res.i1 == res.i2 || res.i1 == res.j2 || res.j1 == res.i2 || res.j1 == res.j2) {
        return false;
    }
    if (res.i1 == res.j1 || res.i2 == res.j2) {
        return false;
    }
    long long s1 = static_cast<long long>(arr[res.i1]) + static_cast<long long>(arr[res.j1]);
    long long s2 = static_cast<long long>(arr[res.i2]) + static_cast<long long>(arr[res.j2]);
    return (s1 == s2 && s1 == res.sum);
}

int main() {
    // Test 1: Truong hop co ban
    {
        std::vector<int> arr = {3, 4, 7, 3, 4};
        NonOverlappingPairs res = {0, 0, 0, 0, 0};
        bool found = findTwoNonOverlappingPairs(arr, res);

        std::cout << "Test 1 | Input: ";
        printArray(arr);
        std::cout << " | Output: ";
        if (found) {
            std::cout << "(" << arr[res.i1] << ", " << arr[res.j1] << ") and ("
                      << arr[res.i2] << ", " << arr[res.j2] << "), sum=" << res.sum;
        } else {
            std::cout << "None";
        }
        std::cout << " | Expected: Found (e.g. sum=7)\n";

        assert(found);
        assert(verifyResult(arr, res));
    }

    // Test 2: Mang it hon 4 phan tu hoac chi co cac cap giao nhau
    {
        std::vector<int> arr = {1, 1, 1};
        NonOverlappingPairs res = {0, 0, 0, 0, 0};
        bool found = findTwoNonOverlappingPairs(arr, res);

        std::cout << "Test 2 | Input: ";
        printArray(arr);
        std::cout << " | Output: " << (found ? "Found" : "None")
                  << " | Expected: None\n";

        assert(!found);
    }

    // Test 3: Mang co so am, so 0 va nhieu cap trung nhau nhung khong co 2 cap doc lap
    {
        std::vector<int> arr = {1, 2, 3, 4};
        NonOverlappingPairs res = {0, 0, 0, 0, 0};
        bool found = findTwoNonOverlappingPairs(arr, res);

        std::cout << "Test 3 | Input: ";
        printArray(arr);
        std::cout << " | Output: ";
        if (found) {
            std::cout << "(" << arr[res.i1] << ", " << arr[res.j1] << ") and ("
                      << arr[res.i2] << ", " << arr[res.j2] << "), sum=" << res.sum;
        } else {
            std::cout << "None";
        }
        std::cout << " | Expected: Found (1, 4) and (2, 3), sum=5\n";

        assert(found);
        assert(verifyResult(arr, res));
        assert(res.sum == 5);
    }

    // Test 4: Mang chua so am va chi co cap giao nhau (khong hop le)
    {
        std::vector<int> arr = {-5, 5, 5, 10};
        NonOverlappingPairs res = {0, 0, 0, 0, 0};
        bool found = findTwoNonOverlappingPairs(arr, res);

        std::cout << "Test 4 | Input: ";
        printArray(arr);
        std::cout << " | Output: " << (found ? "Found" : "None")
                  << " | Expected: None\n";

        assert(!found);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
