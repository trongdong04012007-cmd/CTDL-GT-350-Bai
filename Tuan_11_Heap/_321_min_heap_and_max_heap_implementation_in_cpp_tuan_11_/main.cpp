#include <cassert>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

// Lop BinaryHeap tong quat dung chung logic cho ca MinHeap va MaxHeap.
// Compare(a, b) == true nghia la a co do uu tien cao hon b (nam gan goc hon).
template <typename Compare>
class BinaryHeap {
private:
    std::vector<int> data;
    Compare higherPriority;

    void siftUp(int idx) {
        while (idx > 0) {
            int p = (idx - 1) / 2;
            if (higherPriority(data[idx], data[p])) {
                std::swap(data[idx], data[p]);
                idx = p;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        int n = static_cast<int>(data.size());
        while (true) {
            int best = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < n && higherPriority(data[left], data[best])) {
                best = left;
            }
            if (right < n && higherPriority(data[right], data[best])) {
                best = right;
            }
            if (best == idx) {
                break;
            }
            std::swap(data[idx], data[best]);
            idx = best;
        }
    }

public:
    BinaryHeap() {}

    // Xay dung Heap tu mang trong thoi gian O(N) (thuat toan Floyd)
    explicit BinaryHeap(const std::vector<int>& arr) : data(arr) {
        int n = static_cast<int>(data.size());
        for (int i = (n / 2) - 1; i >= 0; --i) {
            siftDown(i);
        }
    }

    bool empty() const { return data.empty(); }
    int size() const { return static_cast<int>(data.size()); }

    int top() const {
        assert(!data.empty());
        return data[0];
    }

    void push(int val) {
        data.push_back(val);
        siftUp(static_cast<int>(data.size()) - 1);
    }

    int pop() {
        assert(!data.empty());
        int root = data[0];
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) {
            siftDown(0);
        }
        return root;
    }

    bool isValid() const {
        int n = static_cast<int>(data.size());
        for (int i = 0; i < n; ++i) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            if (l < n && higherPriority(data[l], data[i])) return false;
            if (r < n && higherPriority(data[r], data[i])) return false;
        }
        return true;
    }
};

typedef BinaryHeap<std::less<int> > MinHeap;
typedef BinaryHeap<std::greater<int> > MaxHeap;

template <typename HeapType>
std::vector<int> drainHeap(HeapType& h) {
    std::vector<int> res;
    while (!h.empty()) {
        res.push_back(h.pop());
        assert(h.isValid());
    }
    return res;
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Day so co ban voi MinHeap va MaxHeap (push tung phan tu)
    std::vector<int> input1 = {10, 4, 15, 20, 0, 8};
    MinHeap minH1;
    MaxHeap maxH1;
    for (size_t i = 0; i < input1.size(); ++i) {
        minH1.push(input1[i]);
        maxH1.push(input1[i]);
        assert(minH1.isValid() && maxH1.isValid());
    }
    assert(minH1.top() == 0);
    assert(maxH1.top() == 20);
    std::vector<int> outMin1 = drainHeap(minH1);
    std::vector<int> outMax1 = drainHeap(maxH1);
    std::vector<int> expMin1 = {0, 4, 8, 10, 15, 20};
    std::vector<int> expMax1 = {20, 15, 10, 8, 4, 0};

    std::cout << "Test 1 | Input = "; printVec(input1);
    std::cout << " | MinHeap = "; printVec(outMin1);
    std::cout << " | MaxHeap = "; printVec(outMax1);
    std::cout << "\n";
    assert(outMin1 == expMin1);
    assert(outMax1 == expMax1);

    // Test 2: Truong hop bien - Heap rong va 1 phan tu
    MinHeap minEmpty;
    assert(minEmpty.empty() && minEmpty.size() == 0);
    minEmpty.push(42);
    assert(minEmpty.size() == 1 && minEmpty.top() == 42);
    assert(minEmpty.pop() == 42 && minEmpty.empty());
    std::cout << "Test 2 | Input = [42] | Output = 42 | Expected = 42\n";

    // Test 3: Build O(N) voi so am va phan tu trung lap
    std::vector<int> input3 = {-3, -10, 5, -3, 0, 5};
    MinHeap minH3(input3);
    MaxHeap maxH3(input3);
    assert(minH3.isValid() && maxH3.isValid());
    std::vector<int> outMin3 = drainHeap(minH3);
    std::vector<int> outMax3 = drainHeap(maxH3);
    std::vector<int> expMin3 = {-10, -3, -3, 0, 5, 5};
    std::vector<int> expMax3 = {5, 5, 0, -3, -3, -10};

    std::cout << "Test 3 | Input = "; printVec(input3);
    std::cout << " | MinHeap = "; printVec(outMin3);
    std::cout << " | MaxHeap = "; printVec(outMax3);
    std::cout << "\n";
    assert(outMin3 == expMin3);
    assert(outMax3 == expMax3);

    std::cout << "All tests passed!\n";
    return 0;
}
