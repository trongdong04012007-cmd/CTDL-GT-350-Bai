#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tron hai nua [left..mid] va [mid+1..right] theo thu tu tang dan va dem surpasser
void mergeAndCount(std::vector<std::pair<int, int> >& items, int left, int mid, int right,
                   std::vector<int>& surpasserCount) {
    std::vector<std::pair<int, int> > temp;
    temp.reserve(static_cast<size_t>(right - left + 1));

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (items[i].first < items[j].first) {
            // Tat ca phan tu tu j den right deu nam ben phai va lon hon han items[i]
            surpasserCount[items[i].second] += (right - j + 1);
            temp.push_back(items[i]);
            ++i;
        } else {
            // Neu items[j] <= items[i], dua items[j] vao truoc de dam bao tinh nghiem ngat (<)
            temp.push_back(items[j]);
            ++j;
        }
    }

    while (i <= mid) {
        temp.push_back(items[i]);
        ++i;
    }

    while (j <= right) {
        temp.push_back(items[j]);
        ++j;
    }

    for (size_t k = 0; k < temp.size(); ++k) {
        items[left + static_cast<int>(k)] = temp[k];
    }
}

void mergeSortCount(std::vector<std::pair<int, int> >& items, int left, int right,
                    std::vector<int>& surpasserCount) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortCount(items, left, mid, surpasserCount);
    mergeSortCount(items, mid + 1, right, surpasserCount);
    mergeAndCount(items, left, mid, right, surpasserCount);
}

// Tinh so luong surpasser cho moi phan tu trong mang
std::vector<int> findSurpasserCounts(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    std::vector<int> surpasserCount(n, 0);
    if (n <= 1) {
        return surpasserCount;
    }

    std::vector<std::pair<int, int> > items(n);
    for (int i = 0; i < n; ++i) {
        items[i] = std::make_pair(nums[i], i);
    }

    mergeSortCount(items, 0, n - 1, surpasserCount);
    return surpasserCount;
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
    // Test 1: Mang co ban gom cac phan tu phan biet
    {
        std::vector<int> nums = {4, 6, 3, 9, 7, 10};
        std::vector<int> out = findSurpasserCounts(nums);
        std::vector<int> expected = {4, 3, 3, 1, 1, 0};

        std::cout << "Test 1 | Input: ";
        printVector(nums);
        std::cout << " | Output: ";
        printVector(out);
        std::cout << " | Expected: ";
        printVector(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 2: Mang co phan tu trung lap
    {
        std::vector<int> nums = {2, 2, 3, 2, 4};
        std::vector<int> out = findSurpasserCounts(nums);
        std::vector<int> expected = {2, 2, 1, 1, 0};

        std::cout << "Test 2 | Input: ";
        printVector(nums);
        std::cout << " | Output: ";
        printVector(out);
        std::cout << " | Expected: ";
        printVector(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 3: Mang giam dan hoan toan va mang rong / 1 phan tu
    {
        std::vector<int> numsDesc = {5, 4, 3, 2, 1};
        std::vector<int> outDesc = findSurpasserCounts(numsDesc);
        std::vector<int> expectedDesc = {0, 0, 0, 0, 0};

        std::cout << "Test 3a | Input: ";
        printVector(numsDesc);
        std::cout << " | Output: ";
        printVector(outDesc);
        std::cout << " | Expected: ";
        printVector(expectedDesc);
        std::cout << "\n";
        assert(outDesc == expectedDesc);

        std::vector<int> numsEmpty;
        std::vector<int> outEmpty = findSurpasserCounts(numsEmpty);
        std::cout << "Test 3b | Input: [] | Output: ";
        printVector(outEmpty);
        std::cout << " | Expected: []\n";
        assert(outEmpty.empty());
    }

    std::cout << "All tests passed!\n";
    return 0;
}
