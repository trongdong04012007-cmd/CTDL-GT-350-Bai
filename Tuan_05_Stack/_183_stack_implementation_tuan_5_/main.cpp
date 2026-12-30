#include <iostream>
#include <stdexcept>
#include <vector>
#include <cassert>

// Cai dat Stack bang mang dong voi suc chua xac dinh
class ArrayStack {
private:
    int* arr_;
    int capacity_;
    int topIndex_;

public:
    explicit ArrayStack(int capacity)
        : arr_(nullptr), capacity_(capacity), topIndex_(-1) {
        if (capacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }
        arr_ = new int[capacity_];
    }

    // Copy constructor
    ArrayStack(const ArrayStack& other)
        : arr_(new int[other.capacity_]),
          capacity_(other.capacity_),
          topIndex_(other.topIndex_) {
        for (int i = 0; i <= topIndex_; ++i) {
            arr_[i] = other.arr_[i];
        }
    }

    ArrayStack& operator=(const ArrayStack& other) {
        if (this != &other) {
            int* newArr = new int[other.capacity_];
            for (int i = 0; i <= other.topIndex_; ++i) {
                newArr[i] = other.arr_[i];
            }
            delete[] arr_;
            arr_ = newArr;
            capacity_ = other.capacity_;
            topIndex_ = other.topIndex_;
        }
        return *this;
    }

    ~ArrayStack() {
        delete[] arr_;
    }

    bool isEmpty() const {
        return topIndex_ == -1;
    }

    bool isFull() const {
        return topIndex_ == capacity_ - 1;
    }

    int size() const {
        return topIndex_ + 1;
    }

    int capacity() const {
        return capacity_;
    }

    // Them phan tu vao dinh stack - O(1)
    void push(int x) {
        if (isFull()) {
            throw std::overflow_error("Stack overflow");
        }
        arr_[++topIndex_] = x;
    }

    // Xem phan tu tai dinh stack - O(1)
    int peek() const {
        if (isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return arr_[topIndex_];
    }

    // Lay va xoa phan tu tai dinh stack - O(1)
    int pop() {
        if (isEmpty()) {
            throw std::underflow_error("Stack underflow");
        }
        return arr_[topIndex_--];
    }
};

int main() {
    // Test 1: Cac thao tac co ban tren ArrayStack suc chua 5
    ArrayStack st1(5);
    st1.push(1);
    st1.push(2);
    st1.push(3);
    assert(st1.peek() == 3);
    int firstPop = st1.pop();
    st1.push(4);

    std::vector<int> remaining1;
    while (!st1.isEmpty()) {
        remaining1.push_back(st1.pop());
    }
    std::vector<int> expected1 = {4, 2, 1};

    std::cout << "Test 1 (Basic ArrayStack operations, capacity=5):\n";
    std::cout << "  Input: push(1,2,3), pop(), push(4), then pop all\n";
    std::cout << "  Output: firstPop=" << firstPop << ", remaining=["
              << remaining1[0] << ", " << remaining1[1] << ", " << remaining1[2] << "]\n";
    std::cout << "  Expected: firstPop=3, remaining=[4, 2, 1]\n";
    assert(firstPop == 3);
    assert(remaining1 == expected1);

    // Test 2: Truong hop bien - Overflow va Underflow voi suc chua = 1
    ArrayStack st2(1);
    bool caughtUnderflowPop = false;
    bool caughtUnderflowPeek = false;
    bool caughtOverflowPush = false;

    try { st2.pop(); } catch (const std::underflow_error&) { caughtUnderflowPop = true; }
    try { st2.peek(); } catch (const std::underflow_error&) { caughtUnderflowPeek = true; }

    st2.push(77);
    assert(st2.isFull() && st2.size() == 1);

    try { st2.push(88); } catch (const std::overflow_error&) { caughtOverflowPush = true; }

    std::cout << "Test 2 (Boundary: underflow & overflow on capacity=1):\n";
    std::cout << "  Input: empty pop/peek, push(77), push(88)\n";
    std::cout << "  Output: underflowPop=" << caughtUnderflowPop
              << ", underflowPeek=" << caughtUnderflowPeek
              << ", overflowPush=" << caughtOverflowPush << ", top=" << st2.peek() << "\n";
    std::cout << "  Expected: underflowPop=1, underflowPeek=1, overflowPush=1, top=77\n";
    assert(caughtUnderflowPop && caughtUnderflowPeek && caughtOverflowPush);
    assert(st2.pop() == 77 && st2.isEmpty());

    // Test 3: Lap day -> lam rong -> tai su dung voi gia tri am & trung lap
    ArrayStack st3(3);
    st3.push(-10);
    st3.push(0);
    st3.push(-10);
    assert(st3.isFull());
    assert(st3.pop() == -10);
    assert(st3.pop() == 0);
    assert(st3.pop() == -10);
    assert(st3.isEmpty());

    st3.push(5);
    st3.push(5);
    std::cout << "Test 3 (Fill -> empty -> reuse with negatives & duplicates):\n";
    std::cout << "  Input: fill [-10, 0, -10], empty all, refill [5, 5]\n";
    std::cout << "  Output: size=" << st3.size() << ", top=" << st3.peek() << ", isFull=" << st3.isFull() << "\n";
    std::cout << "  Expected: size=2, top=5, isFull=0\n";
    assert(st3.size() == 2 && st3.peek() == 5 && !st3.isFull());

    std::cout << "All tests passed!\n";
    return 0;
}
