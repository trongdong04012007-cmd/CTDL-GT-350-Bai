#include <cassert>
#include <iostream>
#include <queue>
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

// Tron M danh sach da sap xep co do dai khac nhau bang Min-Heap
std::vector<int> mergeSortedLists(const std::vector<std::vector<int> >& lists) {
    std::priority_queue<HeapNode, std::vector<HeapNode>, CompareNode> minHeap;
    size_t totalSize = 0;

    // Dua phan tu dau tien cua moi danh sach khac rong vao Min-Heap
    for (size_t i = 0; i < lists.size(); ++i) {
        totalSize += lists[i].size();
        if (!lists[i].empty()) {
            minHeap.push(HeapNode(lists[i][0], i, 0));
        }
    }

    std::vector<int> result;
    result.reserve(totalSize);

    // Lay dan phan tu nho nhat va day phan tu ke tiep cung danh sach vao Heap
    while (!minHeap.empty()) {
        HeapNode top = minHeap.top();
        minHeap.pop();
        result.push_back(top.value);

        size_t nextIdx = top.elemIdx + 1;
        if (nextIdx < lists[top.listIdx].size()) {
            minHeap.push(HeapNode(lists[top.listIdx][nextIdx], top.listIdx, nextIdx));
        }
    }

    return result;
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
    // Test 1: Nhieu danh sach co do dai khac nhau, co so am va trung lap
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{10, 20, 30, 40});
        lists.push_back(std::vector<int>{-5, 15, 25});
        lists.push_back(std::vector<int>{20, 27, 29, 37, 48, 50});
        lists.push_back(std::vector<int>{-10, 0});

        std::vector<int> expected{-10, -5, 0, 10, 15, 20, 20, 25, 27, 29, 30, 37, 40, 48, 50};
        std::vector<int> output = mergeSortedLists(lists);

        std::cout << "Test 1\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Co danh sach rong xen ke va danh sach toan rong
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{});
        lists.push_back(std::vector<int>{2, 4, 6});
        lists.push_back(std::vector<int>{});
        lists.push_back(std::vector<int>{1, 3});

        std::vector<int> expected{1, 2, 3, 4, 6};
        std::vector<int> output = mergeSortedLists(lists);

        std::cout << "Test 2\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);

        std::vector<std::vector<int> > allEmpty(3);
        assert(mergeSortedLists(allEmpty).empty());
    }

    // Test 3: Cac danh sach chi co 1 phan tu va truong hop chi co 1 danh sach
    {
        std::vector<std::vector<int> > lists;
        lists.push_back(std::vector<int>{9});
        lists.push_back(std::vector<int>{1});
        lists.push_back(std::vector<int>{5});
        lists.push_back(std::vector<int>{3});

        std::vector<int> expected{1, 3, 5, 9};
        std::vector<int> output = mergeSortedLists(lists);

        std::cout << "Test 3\nInput: ";
        printLists(lists);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);

        std::vector<std::vector<int> > singleList;
        singleList.push_back(std::vector<int>{-3, 0, 7});
        std::vector<int> expectedSingle{-3, 0, 7};
        assert(mergeSortedLists(singleList) == expectedSingle);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
