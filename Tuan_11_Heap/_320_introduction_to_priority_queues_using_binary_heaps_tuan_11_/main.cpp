#include <cassert>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

// Hang doi uu tien (Priority Queue) cai dat bang Max Binary Heap (chi so bat dau tu 0)
class PriorityQueue {
private:
    std::vector<int> heap;

    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return 2 * i + 1; }
    int rightChild(int i) const { return 2 * i + 2; }

    // Day phan tu tai vi tri i len tren de khoi phuc tinh chat Max-Heap
    void siftUp(int i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            std::swap(heap[parent(i)], heap[i]);
            i = parent(i);
        }
    }

    // Day phan tu tai vi tri i xuong duoi de khoi phuc tinh chat Max-Heap
    void siftDown(int i) {
        int n = static_cast<int>(heap.size());
        while (true) {
            int largest = i;
            int l = leftChild(i);
            int r = rightChild(i);

            if (l < n && heap[l] > heap[largest]) {
                largest = l;
            }
            if (r < n && heap[r] > heap[largest]) {
                largest = r;
            }
            if (largest == i) {
                break;
            }
            std::swap(heap[i], heap[largest]);
            i = largest;
        }
    }

public:
    bool empty() const { return heap.empty(); }
    int size() const { return static_cast<int>(heap.size()); }

    int getMax() const {
        assert(!heap.empty());
        return heap[0];
    }

    // Them mot phan tu moi voi do uu tien p
    void insert(int p) {
        heap.push_back(p);
        siftUp(static_cast<int>(heap.size()) - 1);
    }

    // Lay va xoa phan tu co do uu tien lon nhat
    int extractMax() {
        assert(!heap.empty());
        int result = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            siftDown(0);
        }
        return result;
    }

    // Thay doi do uu tien tai chi so i thanh newPriority
    void changePriority(int i, int newPriority) {
        assert(i >= 0 && i < static_cast<int>(heap.size()));
        int oldPriority = heap[i];
        heap[i] = newPriority;
        if (newPriority > oldPriority) {
            siftUp(i);
        } else if (newPriority < oldPriority) {
            siftDown(i);
        }
    }

    // Xoa phan tu tai chi so i ma khong lo tran so
    void removeAt(int i) {
        int n = static_cast<int>(heap.size());
        assert(i >= 0 && i < n);
        if (i == n - 1) {
            heap.pop_back();
            return;
        }
        int oldVal = heap[i];
        heap[i] = heap.back();
        heap.pop_back();
        if (heap[i] > oldVal) {
            siftUp(i);
        } else if (heap[i] < oldVal) {
            siftDown(i);
        }
    }

    // Kiem tra bat bien Max-Heap
    bool isValidMaxHeap() const {
        int n = static_cast<int>(heap.size());
        for (int i = 0; i <= (n - 2) / 2 && n > 1; ++i) {
            int l = leftChild(i);
            int r = rightChild(i);
            if (l < n && heap[i] < heap[l]) return false;
            if (r < n && heap[i] < heap[r]) return false;
        }
        return true;
    }

    const std::vector<int>& data() const { return heap; }
};

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chen nhieu phan tu va rut dan theo thu tu uu tien giam dan
    PriorityQueue pq1;
    std::vector<int> input1 = {45, 20, 14, 12, 31, 7, 11, 13, 7};
    for (size_t i = 0; i < input1.size(); ++i) {
        pq1.insert(input1[i]);
        assert(pq1.isValidMaxHeap());
    }
    assert(pq1.getMax() == 45);
    std::vector<int> extracted1;
    while (!pq1.empty()) {
        extracted1.push_back(pq1.extractMax());
        assert(pq1.isValidMaxHeap());
    }
    std::vector<int> expected1 = {45, 31, 20, 14, 13, 12, 11, 7, 7};
    std::cout << "Test 1 | Input = "; printVec(input1);
    std::cout << " | Output = "; printVec(extracted1);
    std::cout << " | Expected = "; printVec(expected1);
    std::cout << "\n";
    assert(extracted1 == expected1);

    // Test 2: Thay doi do uu tien (changePriority) va xoa phan tu (removeAt)
    PriorityQueue pq2;
    std::vector<int> input2 = {10, 20, 30, 40, 50};
    for (size_t i = 0; i < input2.size(); ++i) {
        pq2.insert(input2[i]);
    }
    pq2.changePriority(2, 60); // Tang uu tien mot phan tu len 60
    assert(pq2.isValidMaxHeap());
    assert(pq2.getMax() == 60);

    pq2.removeAt(1); // Xoa phan tu tai chi so 1
    assert(pq2.isValidMaxHeap());
    assert(pq2.size() == 4);

    int topAfter = pq2.extractMax();
    std::cout << "Test 2 | Input = [10,20,30,40,50] + change(idx 2->60) + remove(idx 1)"
              << " | Output top = " << topAfter << " | Expected = 60\n";
    assert(topAfter == 60);

    // Test 3: Truong hop bien - 1 phan tu, so am va gia tri trung lap
    PriorityQueue pq3;
    assert(pq3.empty());
    pq3.insert(-5);
    assert(pq3.size() == 1 && pq3.getMax() == -5);
    pq3.insert(0);
    pq3.insert(-5);
    pq3.insert(10);
    pq3.insert(10);
    std::vector<int> extracted3;
    while (!pq3.empty()) {
        extracted3.push_back(pq3.extractMax());
    }
    std::vector<int> expected3 = {10, 10, 0, -5, -5};
    std::cout << "Test 3 | Input = [-5, 0, -5, 10, 10] | Output = "; printVec(extracted3);
    std::cout << " | Expected = "; printVec(expected3);
    std::cout << "\n";
    assert(extracted3 == expected3);

    std::cout << "All tests passed!\n";
    return 0;
}
