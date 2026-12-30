#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct HeapNode {
    int value;
    size_t listIdx;
    size_t elemIdx;

    HeapNode(int v, size_t l, size_t e) : value(v), listIdx(l), elemIdx(e) {}
};

struct CompareNode {
    bool operator()(const HeapNode& a, const HeapNode& b) const {
        return a.value > b.value;
    }
};

// Tim doan [low, high] ngan nhat chua it nhat 1 phan tu tu moi danh sach
std::pair<int, int> findSmallestRange(const std::vector<std::vector<int> >& lists) {
    if (lists.empty()) {
        return std::make_pair(0, -1);
    }

    std::priority_queue<HeapNode, std::vector<HeapNode>, CompareNode> minHeap;
    int currentMax = lists[0].empty() ? 0 : lists[0][0];

    // Dua phan tu dau tien cua moi danh sach vao Min-Heap va cap nhat currentMax
    for (size_t i = 0; i < lists.size(); ++i) {
        if (lists[i].empty()) {
            return std::make_pair(0, -1);
        }
        int val = lists[i][0];
        if (val > currentMax) {
            currentMax = val;
        }
        minHeap.push(HeapNode(val, i, 0));
    }

    int bestLow = minHeap.top().value;
    int bestHigh = currentMax;

    // Thu hep doan bang cach luon day phan tu nho nhat hien tai len phan tu ke tiep cua no
    while (true) {
        HeapNode top = minHeap.top();
        minHeap.pop();

        int currentMin = top.value;
        long long curLen = static_cast<long long>(currentMax) - static_cast<long long>(currentMin);
        long long bestLen = static_cast<long long>(bestHigh) - static_cast<long long>(bestLow);

        if (curLen < bestLen || (curLen == bestLen && currentMin < bestLow)) {
            bestLow = currentMin;
            bestHigh = currentMax;
        }

        size_t nextIdx = top.elemIdx + 1;
        if (nextIdx >= lists[top.listIdx].size()) {
            break;
        }

        int nextVal = lists[top.listIdx][nextIdx];
        if (nextVal > currentMax) {
            currentMax = nextVal;
        }
        minHeap.push(HeapNode(nextVal, top.listIdx, nextIdx));
    }

    return std::make_pair(bestLow, bestHigh);
}

static void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

static void printLists(const std::vector<std::vector<int> >& lists) {
    std::cout << "[";
    for (size_t i = 0; i < lists.size(); ++i) {
        if (i > 0) std::cout << ", ";
        printVector(lists[i]);
    }
    std::cout << "]";
}

int main() {
    // Test 1: 4 danh sach co do dai khac nhau
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{3, 6, 8, 10, 15});
        lists.push_back(std::vector<int>{1, 5, 12});
        lists.push_back(std::vector<int>{4, 8, 15, 16});
        lists.push_back(std::vector<int>{2, 6});

        std::pair<int, int> expected = std::make_pair(4, 6);
        std::pair<int, int> output = findSmallestRange(lists);

        std::cout << "Test 1\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: [" << output.first << ", " << output.second << "]"
                  << "\nExpected: [" << expected.first << ", " << expected.second << "]\n\n";
        assert(output == expected);
    }

    // Test 2: 3 danh sach dien hinh
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{4, 10, 15, 24, 26});
        lists.push_back(std::vector<int>{0, 9, 12, 20});
        lists.push_back(std::vector<int>{5, 18, 22, 30});

        std::pair<int, int> expected = std::make_pair(20, 24);
        std::pair<int, int> output = findSmallestRange(lists);

        std::cout << "Test 2\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: [" << output.first << ", " << output.second << "]"
                  << "\nExpected: [" << expected.first << ", " << expected.second << "]\n\n";
        assert(output == expected);
    }

    // Test 3: Danh sach chua so am va truong hop bien (moi danh sach 1 phan tu bang nhau)
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{-10, -2, 5});
        lists.push_back(std::vector<int>{-4, 1});
        lists.push_back(std::vector<int>{-3, 8});

        std::pair<int, int> expected = std::make_pair(-4, -2);
        std::pair<int, int> output = findSmallestRange(lists);

        std::cout << "Test 3\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: [" << output.first << ", " << output.second << "]"
                  << "\nExpected: [" << expected.first << ", " << expected.second << "]\n\n";
        assert(output == expected);

        std::vector<std::vector<int> > sameSingle;
        sameSingle.push_back(std::vector<int>{7});
        sameSingle.push_back(std::vector<int>{7});
        sameSingle.push_back(std::vector<int>{7});
        assert(findSmallestRange(sameSingle) == std::make_pair(7, 7));
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
