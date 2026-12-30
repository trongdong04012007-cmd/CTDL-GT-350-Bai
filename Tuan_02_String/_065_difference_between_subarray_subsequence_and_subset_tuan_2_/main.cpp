#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Sinh tat ca mang con lien tiep (Subarray) khac rong - giu nguyen thu tu va tinh lien tiep
std::vector<std::vector<int> > generateSubarrays(const std::vector<int>& arr) {
    std::vector<std::vector<int> > result;
    int n = static_cast<int>(arr.size());
    for (int start = 0; start < n; ++start) {
        std::vector<int> current;
        for (int end = start; end < n; ++end) {
            current.push_back(arr[end]);
            result.push_back(current);
        }
    }
    return result;
}

// Ham de quy quay lui sinh tat ca day con (Subsequence) khac rong - giu thu tu tuong doi, khong can lien tiep
void backtrackSubsequences(const std::vector<int>& arr, int idx,
                           std::vector<int>& current,
                           std::vector<std::vector<int> >& result) {
    if (idx == static_cast<int>(arr.size())) {
        if (!current.empty()) {
            result.push_back(current);
        }
        return;
    }
    // Lua chon 1: chon phan tu arr[idx]
    current.push_back(arr[idx]);
    backtrackSubsequences(arr, idx + 1, current, result);
    current.pop_back();

    // Lua chon 2: bo qua phan tu arr[idx]
    backtrackSubsequences(arr, idx + 1, current, result);
}

std::vector<std::vector<int> > generateSubsequences(const std::vector<int>& arr) {
    std::vector<std::vector<int> > result;
    std::vector<int> current;
    backtrackSubsequences(arr, 0, current, result);
    return result;
}

// Ham de quy sinh tat ca tap con (Subset) cua tap cac phan tu phan biet (bao gom tap rong)
void backtrackSubsets(const std::vector<int>& uniqueSorted, int idx,
                      std::vector<int>& current,
                      std::vector<std::vector<int> >& result) {
    if (idx == static_cast<int>(uniqueSorted.size())) {
        result.push_back(current);
        return;
    }
    // Bo qua phan tu hien tai
    backtrackSubsets(uniqueSorted, idx + 1, current, result);

    // Chon phan tu hien tai
    current.push_back(uniqueSorted[idx]);
    backtrackSubsets(uniqueSorted, idx + 1, current, result);
    current.pop_back();
}

std::vector<std::vector<int> > generateSubsets(const std::vector<int>& arr) {
    // Tap hop khong chua phan tu trung lap va khong phu thuoc thu tu
    std::vector<int> uniqueSorted = arr;
    std::sort(uniqueSorted.begin(), uniqueSorted.end());
    uniqueSorted.erase(std::unique(uniqueSorted.begin(), uniqueSorted.end()),
                       uniqueSorted.end());

    std::vector<std::vector<int> > result;
    std::vector<int> current;
    backtrackSubsets(uniqueSorted, 0, current, result);
    return result;
}

std::string vecToString(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

std::string listOfVecToString(const std::vector<std::vector<int> >& items) {
    std::ostringstream oss;
    oss << "{";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << vecToString(items[i]);
    }
    oss << "}";
    return oss.str();
}

int main() {
    // Test 1: Mang co ban voi cac phan tu phan biet {1, 2, 3}
    {
        std::vector<int> arr;
        arr.push_back(1);
        arr.push_back(2);
        arr.push_back(3);

        std::vector<std::vector<int> > subarrays = generateSubarrays(arr);
        std::vector<std::vector<int> > subsequences = generateSubsequences(arr);
        std::vector<std::vector<int> > subsets = generateSubsets(arr);

        std::cout << "Test 1 - Input: " << vecToString(arr) << "\n";
        std::cout << "  Output: subarrays=" << subarrays.size()
                  << ", subsequences=" << subsequences.size()
                  << ", subsets=" << subsets.size() << "\n";
        std::cout << "  Subarrays: " << listOfVecToString(subarrays) << "\n";
        std::cout << "  Subsequences: " << listOfVecToString(subsequences) << "\n";
        std::cout << "  Subsets: " << listOfVecToString(subsets) << "\n";
        std::cout << "  Expected: subarrays=6, subsequences=7, subsets=8\n";

        assert(subarrays.size() == 6);
        assert(subsequences.size() == 7);
        assert(subsets.size() == 8);
        // [1, 3] la subsequence nhung KHONG phai subarray
        std::vector<int> nonContig;
        nonContig.push_back(1);
        nonContig.push_back(3);
        assert(std::find(subarrays.begin(), subarrays.end(), nonContig) == subarrays.end());
        assert(std::find(subsequences.begin(), subsequences.end(), nonContig) != subsequences.end());
    }

    // Test 2: Truong hop bien - mang rong {}
    {
        std::vector<int> arr;
        std::vector<std::vector<int> > subarrays = generateSubarrays(arr);
        std::vector<std::vector<int> > subsequences = generateSubsequences(arr);
        std::vector<std::vector<int> > subsets = generateSubsets(arr);

        std::cout << "Test 2 - Input: " << vecToString(arr) << "\n";
        std::cout << "  Output: subarrays=" << subarrays.size()
                  << ", subsequences=" << subsequences.size()
                  << ", subsets=" << subsets.size() << "\n";
        std::cout << "  Expected: subarrays=0, subsequences=0, subsets=1\n";

        assert(subarrays.size() == 0);
        assert(subsequences.size() == 0);
        assert(subsets.size() == 1);
        assert(subsets[0].empty());
    }

    // Test 3: Truong hop bien - mang 1 phan tu am {-5}
    {
        std::vector<int> arr;
        arr.push_back(-5);

        std::vector<std::vector<int> > subarrays = generateSubarrays(arr);
        std::vector<std::vector<int> > subsequences = generateSubsequences(arr);
        std::vector<std::vector<int> > subsets = generateSubsets(arr);

        std::cout << "Test 3 - Input: " << vecToString(arr) << "\n";
        std::cout << "  Output: subarrays=" << subarrays.size()
                  << ", subsequences=" << subsequences.size()
                  << ", subsets=" << subsets.size() << "\n";
        std::cout << "  Expected: subarrays=1, subsequences=1, subsets=2\n";

        assert(subarrays.size() == 1);
        assert(subsequences.size() == 1);
        assert(subsets.size() == 2);
    }

    // Test 4: Truong hop dac biet - mang co phan tu trung lap {2, 1, 2}
    {
        std::vector<int> arr;
        arr.push_back(2);
        arr.push_back(1);
        arr.push_back(2);

        std::vector<std::vector<int> > subarrays = generateSubarrays(arr);
        std::vector<std::vector<int> > subsequences = generateSubsequences(arr);
        std::vector<std::vector<int> > subsets = generateSubsets(arr);

        std::cout << "Test 4 - Input: " << vecToString(arr) << "\n";
        std::cout << "  Output: subarrays=" << subarrays.size()
                  << ", subsequences=" << subsequences.size()
                  << ", subsets=" << subsets.size() << "\n";
        std::cout << "  Expected: subarrays=6, subsequences=7, subsets=4\n";

        assert(subarrays.size() == 6);
        assert(subsequences.size() == 7);
        // Tap hop chi giu 2 phan tu phan biet {1, 2} -> 2^2 = 4 tap con
        assert(subsets.size() == 4);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
