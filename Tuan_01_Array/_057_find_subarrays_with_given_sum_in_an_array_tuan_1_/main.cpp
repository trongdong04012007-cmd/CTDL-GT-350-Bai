#include <iostream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <cassert>

// Tim tat ca cac mang con lien tiep [start, end] co tong bang target bang Prefix Sum + Hash Map
std::vector<std::pair<int, int> > findSubarraysWithSum(const std::vector<int>& arr, long long target) {
    std::vector<std::pair<int, int> > result;
    // Bang bam anh xa gia tri tong tien to toi danh sach cac chi so ket thuc tuong ung
    std::unordered_map<long long, std::vector<int> > prefixIndices;

    // Tong tien to bang 0 truoc chi so 0 (tai vi tri -1)
    prefixIndices[0].push_back(-1);

    long long currentSum = 0;
    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n; ++i) {
        currentSum += static_cast<long long>(arr[i]);
        long long needed = currentSum - target;

        std::unordered_map<long long, std::vector<int> >::const_iterator it = prefixIndices.find(needed);
        if (it != prefixIndices.end()) {
            const std::vector<int>& starts = it->second;
            for (size_t k = 0; k < starts.size(); ++k) {
                result.push_back(std::make_pair(starts[k] + 1, i));
            }
        }

        prefixIndices[currentSum].push_back(i);
    }

    return result;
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

static void printRanges(const std::vector<std::pair<int, int> >& ranges) {
    std::cout << "[";
    for (size_t i = 0; i < ranges.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "[" << ranges[i].first << ".." << ranges[i].second << "]";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co so duong va so am, nhieu mang con thoa man
    {
        std::vector<int> arr = {3, 4, -7, 1, 3, 3, 1, -4};
        long long target = 7;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(0, 1),
            std::make_pair(0, 5),
            std::make_pair(3, 5),
            std::make_pair(4, 6)
        };
        std::vector<std::pair<int, int> > output = findSubarraysWithSum(arr, target);

        std::cout << "Test 1 | Input: arr=";
        printArray(arr);
        std::cout << ", target=" << target << " | Output: ";
        printRanges(output);
        std::cout << " | Expected: ";
        printRanges(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 2: Mang rong va truong hop khong tim thay mang con
    {
        std::vector<int> emptyArr = {};
        std::vector<std::pair<int, int> > outEmpty = findSubarraysWithSum(emptyArr, 0);
        std::cout << "Test 2a | Input: arr=[], target=0 | Output: ";
        printRanges(outEmpty);
        std::cout << " | Expected: []\n";
        assert(outEmpty.empty());

        std::vector<int> arr = {1, 2, 3};
        std::vector<std::pair<int, int> > outNone = findSubarraysWithSum(arr, 10);
        std::cout << "Test 2b | Input: arr=[1, 2, 3], target=10 | Output: ";
        printRanges(outNone);
        std::cout << " | Expected: []\n";
        assert(outNone.empty());
    }

    // Test 3: Mang toan so 0 voi target = 0 (tat ca mang con deu thoa man)
    {
        std::vector<int> arr = {0, 0, 0};
        long long target = 0;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(0, 0),
            std::make_pair(0, 1),
            std::make_pair(1, 1),
            std::make_pair(0, 2),
            std::make_pair(1, 2),
            std::make_pair(2, 2)
        };
        std::vector<std::pair<int, int> > output = findSubarraysWithSum(arr, target);

        std::cout << "Test 3 | Input: arr=";
        printArray(arr);
        std::cout << ", target=" << target << " | Output: ";
        printRanges(output);
        std::cout << " | Expected: ";
        printRanges(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 4: Target am voi cac phan tu am va duong
    {
        std::vector<int> arr = {-2, 5, -3, -2, 2};
        long long target = -5;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(2, 3)
        };
        std::vector<std::pair<int, int> > output = findSubarraysWithSum(arr, target);

        std::cout << "Test 4 | Input: arr=";
        printArray(arr);
        std::cout << ", target=" << target << " | Output: ";
        printRanges(output);
        std::cout << " | Expected: ";
        printRanges(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
