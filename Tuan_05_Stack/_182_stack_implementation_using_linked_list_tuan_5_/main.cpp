#include <iostream>
#include <stdexcept>
#include <vector>
#include <cassert>

// Cai dat Stack bang danh sach lien ket don
class LinkedStack {
private:
    struct Node {
        int data;
        Node* next;
        Node(int val, Node* nxt) : data(val), next(nxt) {}
    };

    Node* head_;
    int count_;

    void clear() {
        while (head_ != nullptr) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        count_ = 0;
    }

public:
    LinkedStack() : head_(nullptr), count_(0) {}

    // Copy constructor (sao chep sau de tranh loi double-free)
    LinkedStack(const LinkedStack& other) : head_(nullptr), count_(0) {
        if (!other.head_) return;
        std::vector<int> items;
        for (Node* p = other.head_; p != nullptr; p = p->next) {
            items.push_back(p->data);
        }
        for (int i = (int)items.size() - 1; i >= 0; --i) {
            push(items[i]);
        }
    }

    LinkedStack& operator=(const LinkedStack& other) {
        if (this != &other) {
            clear();
            std::vector<int> items;
            for (Node* p = other.head_; p != nullptr; p = p->next) {
                items.push_back(p->data);
            }
            for (int i = (int)items.size() - 1; i >= 0; --i) {
                push(items[i]);
            }
        }
        return *this;
    }

    ~LinkedStack() {
        clear();
    }

    bool isEmpty() const {
        return head_ == nullptr;
    }

    int size() const {
        return count_;
    }

    // Them phan tu vao dinh stack - O(1)
    void push(int x) {
        head_ = new Node(x, head_);
        ++count_;
    }

    // Xem gia tri tai dinh stack - O(1)
    int peek() const {
        if (isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return head_->data;
    }

    // Lay va xoa phan tu tai dinh stack - O(1)
    int pop() {
        if (isEmpty()) {
            throw std::underflow_error("Stack underflow");
        }
        Node* temp = head_;
        int val = temp->data;
        head_ = head_->next;
        delete temp;
        --count_;
        return val;
    }
};

int main() {
    // Test 1: Cac thao tac co ban push, peek, pop, size, isEmpty
    LinkedStack st1;
    st1.push(10);
    st1.push(20);
    st1.push(30);

    std::cout << "Test 1 (Basic push/peek/pop operations):\n";
    std::cout << "  Input: push(10), push(20), push(30)\n";
    assert(st1.size() == 3);
    assert(!st1.isEmpty());
    assert(st1.peek() == 30);

    int p1 = st1.pop();
    int p2 = st1.pop();
    int p3 = st1.pop();
    std::cout << "  Output popped order: [" << p1 << ", " << p2 << ", " << p3 << "], empty = " << st1.isEmpty() << "\n";
    std::cout << "  Expected:            [30, 20, 10], empty = 1\n";
    assert(p1 == 30 && p2 == 20 && p3 == 10);
    assert(st1.isEmpty() && st1.size() == 0);

    // Test 2: Truong hop bien - Stack rong (underflow) va stack 1 phan tu
    LinkedStack st2;
    bool caughtPop = false;
    bool caughtPeek = false;
    try {
        st2.pop();
    } catch (const std::underflow_error&) {
        caughtPop = true;
    }
    try {
        st2.peek();
    } catch (const std::underflow_error&) {
        caughtPeek = true;
    }

    st2.push(99);
    int singleTop = st2.peek();
    int singlePop = st2.pop();

    std::cout << "Test 2 (Empty underflow & single-element edge case):\n";
    std::cout << "  Input: pop/peek on empty stack, then push(99) -> peek -> pop\n";
    std::cout << "  Output: caughtPop=" << caughtPop << ", caughtPeek=" << caughtPeek
              << ", single=" << singlePop << ", empty=" << st2.isEmpty() << "\n";
    std::cout << "  Expected: caughtPop=1, caughtPeek=1, single=99, empty=1\n";
    assert(caughtPop && caughtPeek);
    assert(singleTop == 99 && singlePop == 99 && st2.isEmpty());

    // Test 3: Thao tac xen ke voi gia tri am, 0, trung lap va kiem tra sao chep
    LinkedStack st3;
    st3.push(-5);
    st3.push(0);
    assert(st3.pop() == 0);
    st3.push(-5);
    st3.push(100);

    LinkedStack copySt3(st3); // Sao chep sau
    std::vector<int> poppedOrig;
    while (!st3.isEmpty()) {
        poppedOrig.push_back(st3.pop());
    }
    std::vector<int> poppedCopy;
    while (!copySt3.isEmpty()) {
        poppedCopy.push_back(copySt3.pop());
    }
    std::vector<int> expected3 = {100, -5, -5};

    std::cout << "Test 3 (Interleaved ops with negatives, duplicates & deep copy):\n";
    std::cout << "  Input: push(-5), push(0), pop(), push(-5), push(100)\n";
    std::cout << "  Output:   [" << poppedOrig[0] << ", " << poppedOrig[1] << ", " << poppedOrig[2] << "]\n";
    std::cout << "  Expected: [100, -5, -5]\n";
    assert(poppedOrig == expected3);
    assert(poppedCopy == expected3);

    std::cout << "All tests passed!\n";
    return 0;
}
