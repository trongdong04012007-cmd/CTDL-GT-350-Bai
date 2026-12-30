#include <cassert>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

// Phien ban C++11 tuong duong mo hinh MinHeap / MaxHeap trong Java (dung mang co suc chua dong)
// Cung cap cac phuong thuc quen thuoc nhu insert, peek, poll, heapifyUp, heapifyDown.
template <typename Compare>
class ArrayBinaryHeap {
private:
    std::vector<int> items;
    Compare hasHigherPriority;

    int getLeftChildIndex(int parentIndex) const { return 2 * parentIndex + 1; }
    int getRightChildIndex(int parentIndex) const { return 2 * parentIndex + 2; }
    int getParentIndex(int childIndex) const { return (childIndex - 1) / 2; }

    bool hasLeftChild(int index) const {
        return getLeftChildIndex(index) < static_cast<int>(items.size());
    }
    bool hasRightChild(int index) const {
        return getRightChildIndex(index) < static_cast<int>(items.size());
    }
    bool hasParent(int index) const { return index > 0; }

    void heapifyUp() {
        int index = static_cast<int>(items.size()) - 1;
        while (hasParent(index) &&
               hasHigherPriority(items[index], items[getParentIndex(index)])) {
            int p = getParentIndex(index);
            std::swap(items[p], items[index]);
            index = p;
        }
    }

    void heapifyDown() {
        int index = 0;
        while (hasLeftChild(index)) {
            int preferredChildIndex = getLeftChildIndex(index);
            if (hasRightChild(index) &&
                hasHigherPriority(items[getRightChildIndex(index)], items[preferredChildIndex])) {
                preferredChildIndex = getRightChildIndex(index);
            }
            if (hasHigherPriority(items[index], items[preferredChildIndex]) ||
                items[index] == items[preferredChildIndex]) {
                break;
            }
            std::swap(items[index], items[preferredChildIndex]);
            index = preferredChildIndex;
        }
    }

public:
    bool isEmpty() const { return items.empty(); }
    int size() const { return static_cast<int>(items.size()); }

    int peek() const {
        assert(!items.empty());
        return items[0];
    }

    int poll() {
        assert(!items.empty());
        int item = items[0];
        items[0] = items.back();
        items.pop_back();
        if (!items.empty()) {
            heapifyDown();
        }
        return item;
    }

    void insert(int item) {
        items.push_back(item);
        heapifyUp();
    }

    bool isValidHeap() const {
        int n = static_cast<int>(items.size());
        for (int i = 0; i < n; ++i) {
            if (hasLeftChild(i) &&
                hasHigherPriority(items[getLeftChildIndex(i)], items[i])) {
                return false;
            }
            if (hasRightChild(i) &&
                hasHigherPriority(items[getRightChildIndex(i)], items[i])) {
                return false;
            }
        }
        return true;
    }
};

typedef ArrayBinaryHeap<std::less<int> > JavaStyleMinHeap;
typedef ArrayBinaryHeap<std::greater<int> > JavaStyleMaxHeap;

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chen mang {3, 1, 6, 5, 2, 4} va lay lan luot voi poll()
    std::vector<int> input1 = {3, 1, 6, 5, 2, 4};
    JavaStyleMinHeap minHeap1;
    JavaStyleMaxHeap maxHeap1;
    for (size_t i = 0; i < input1.size(); ++i) {
        minHeap1.insert(input1[i]);
        maxHeap1.insert(input1[i]);
        assert(minHeap1.isValidHeap() && maxHeap1.isValidHeap());
    }
    std::vector<int> minOut1, maxOut1;
    while (!minHeap1.isEmpty()) minOut1.push_back(minHeap1.poll());
    while (!maxHeap1.isEmpty()) maxOut1.push_back(maxHeap1.poll());

    std::vector<int> minExp1 = {1, 2, 3, 4, 5, 6};
    std::vector<int> maxExp1 = {6, 5, 4, 3, 2, 1};
    std::cout << "Test 1 | Input = "; printVec(input1);
    std::cout << " | MinPoll = "; printVec(minOut1);
    std::cout << " | MaxPoll = "; printVec(maxOut1);
    std::cout << "\n";
    assert(minOut1 == minExp1 && maxOut1 == maxExp1);

    // Test 2: Xen ke insert va poll
    JavaStyleMinHeap minHeap2;
    minHeap2.insert(10);
    minHeap2.insert(4);
    minHeap2.insert(15);
    assert(minHeap2.peek() == 4);
    int firstPoll = minHeap2.poll(); // 4
    minHeap2.insert(2);
    minHeap2.insert(20);
    int secondPoll = minHeap2.poll(); // 2
    int thirdPoll = minHeap2.poll(); // 10
    std::cout << "Test 2 | Interleaved polls = [" << firstPoll << ", " << secondPoll
              << ", " << thirdPoll << "] | Expected = [4, 2, 10]\n";
    assert(firstPoll == 4 && secondPoll == 2 && thirdPoll == 10);
    assert(minHeap2.isValidHeap());

    // Test 3: Truong hop bien - rong, 1 phan tu, so am va trung lap
    JavaStyleMaxHeap maxHeap3;
    assert(maxHeap3.isEmpty());
    maxHeap3.insert(-1);
    assert(maxHeap3.peek() == -1 && maxHeap3.size() == 1);
    maxHeap3.insert(-5);
    maxHeap3.insert(-1);
    maxHeap3.insert(0);
    maxHeap3.insert(3);
    std::vector<int> maxOut3;
    while (!maxHeap3.isEmpty()) {
        maxOut3.push_back(maxHeap3.poll());
        assert(maxHeap3.isValidHeap());
    }
    std::vector<int> maxExp3 = {3, 0, -1, -1, -5};
    std::cout << "Test 3 | Input = [-1, -5, -1, 0, 3] | MaxPoll = "; printVec(maxOut3);
    std::cout << " | Expected = "; printVec(maxExp3);
    std::cout << "\n";
    assert(maxOut3 == maxExp3);

    std::cout << "All tests passed!\n";
    return 0;
}
