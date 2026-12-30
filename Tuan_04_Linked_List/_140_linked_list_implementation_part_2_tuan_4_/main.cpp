#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LinkedList {
public:
    struct Node {
        int data;
        Node* next;
        explicit Node(int val) : data(val), next(nullptr) {}
    };

    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    // Copy constructor (deep copy)
    LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
        Node* curr = other.head_;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    // Copy assignment operator (copy-and-swap)
    LinkedList& operator=(LinkedList other) {
        swap(other);
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void swap(LinkedList& other) {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void pushFront(int val) {
        Node* node = new Node(val);
        node->next = head_;
        head_ = node;
        if (tail_ == nullptr) {
            tail_ = node;
        }
        ++size_;
    }

    void pushBack(int val) {
        Node* node = new Node(val);
        if (tail_ == nullptr) {
            head_ = node;
            tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    bool insertAt(int index, int val) {
        if (index < 0 || index > size_) {
            return false;
        }
        if (index == 0) {
            pushFront(val);
            return true;
        }
        if (index == size_) {
            pushBack(val);
            return true;
        }
        Node* prev = head_;
        for (int i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }
        Node* node = new Node(val);
        node->next = prev->next;
        prev->next = node;
        ++size_;
        return true;
    }

    bool popFront() {
        if (head_ == nullptr) {
            return false;
        }
        Node* temp = head_;
        head_ = head_->next;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
        delete temp;
        --size_;
        return true;
    }

    bool removeValue(int val) {
        if (head_ == nullptr) {
            return false;
        }
        if (head_->data == val) {
            return popFront();
        }
        Node* prev = head_;
        while (prev->next != nullptr && prev->next->data != val) {
            prev = prev->next;
        }
        if (prev->next == nullptr) {
            return false;
        }
        Node* target = prev->next;
        prev->next = target->next;
        if (target == tail_) {
            tail_ = prev;
        }
        delete target;
        --size_;
        return true;
    }

    bool removeAt(int index) {
        if (index < 0 || index >= size_) {
            return false;
        }
        if (index == 0) {
            return popFront();
        }
        Node* prev = head_;
        for (int i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }
        Node* target = prev->next;
        prev->next = target->next;
        if (target == tail_) {
            tail_ = prev;
        }
        delete target;
        --size_;
        return true;
    }

    void reverse() {
        if (size_ <= 1) {
            return;
        }
        tail_ = head_;
        Node* prev = nullptr;
        Node* curr = head_;
        while (curr != nullptr) {
            Node* nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }
        head_ = prev;
    }

    void clear() {
        while (head_ != nullptr) {
            Node* nxt = head_->next;
            delete head_;
            head_ = nxt;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    std::vector<int> toVector() const {
        std::vector<int> res;
        Node* curr = head_;
        while (curr != nullptr) {
            res.push_back(curr->data);
            curr = curr->next;
        }
        return res;
    }

private:
    Node* head_;
    Node* tail_;
    int size_;
};

std::string vecToStr(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Chen dau, chen cuoi, chen theo vi tri va dao nguoc
    {
        LinkedList list;
        list.pushBack(10);
        list.pushBack(30);
        list.pushFront(5);
        assert(list.insertAt(2, 20)); // [5, 10, 20, 30]
        assert(list.insertAt(4, 40)); // [5, 10, 20, 30, 40]
        assert(!list.insertAt(99, 1));

        list.reverse(); // [40, 30, 20, 10, 5]
        std::vector<int> output = list.toVector();
        int expArr[] = {40, 30, 20, 10, 5};
        std::vector<int> expected(expArr, expArr + 5);

        std::cout << "Test 1 | Input: push/insert [5,10,20,30,40] + reverse | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
        assert(list.size() == 5);
    }

    // Test 2: Xoa phan tu theo gia tri, theo chi so, va popFront
    {
        LinkedList list;
        list.pushBack(1);
        list.pushBack(2);
        list.pushBack(3);
        list.pushBack(4);

        assert(list.removeValue(3));     // [1, 2, 4]
        assert(!list.removeValue(999));  // khong ton tai
        assert(list.popFront());         // [2, 4]
        assert(list.removeAt(1));        // xoa tail -> [2]
        list.pushBack(9);                // kiem tra tail_ cap nhat dung -> [2, 9]

        std::vector<int> output = list.toVector();
        int expArr[] = {2, 9};
        std::vector<int> expected(expArr, expArr + 2);

        std::cout << "Test 2 | Input: [1,2,3,4] -> remove(3), popFront, removeAt(1), pushBack(9) | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
        assert(list.size() == 2);
    }

    // Test 3: Truong hop bien (danh sach rong, 1 phan tu, sao chep sau)
    {
        LinkedList list;
        assert(list.empty());
        assert(!list.popFront());
        assert(!list.removeValue(1));
        assert(!list.removeAt(0));

        list.pushBack(77);
        LinkedList copyList = list;
        assert(list.popFront());
        assert(list.empty());

        std::vector<int> outputCopy = copyList.toVector();
        std::vector<int> expectedCopy(1, 77);

        std::cout << "Test 3 | Input: empty checks + copy([77]) then clear original | Output: "
                  << vecToStr(outputCopy) << ", origEmpty=" << list.empty()
                  << " | Expected: [77], origEmpty=1\n";
        assert(outputCopy == expectedCopy);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
