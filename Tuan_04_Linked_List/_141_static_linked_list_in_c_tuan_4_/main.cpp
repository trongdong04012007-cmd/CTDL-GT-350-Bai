#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Cai dat Danh sach lien ket tinh (Static / Cursor-based Linked List)
// Khong dung cap phat dong (new/malloc), su dung mang tinh kich thuoc co dinh MAX_CAP
template <int MAX_CAP>
class StaticLinkedList {
public:
    struct Node {
        int data;
        int next; // chi so cua nut tiep theo, -1 tuong ung voi NULL
    };

    StaticLinkedList() : head_(-1), freeHead_(0), size_(0) {
        // Khoi tao danh sach cac o nho trong (free pool)
        for (int i = 0; i < MAX_CAP - 1; ++i) {
            pool_[i].next = i + 1;
        }
        if (MAX_CAP > 0) {
            pool_[MAX_CAP - 1].next = -1;
        }
    }

    bool isEmpty() const { return head_ == -1; }
    bool isFull() const { return freeHead_ == -1; }
    int size() const { return size_; }

    bool pushFront(int val) {
        int idx = allocateNode(val);
        if (idx == -1) {
            return false;
        }
        pool_[idx].next = head_;
        head_ = idx;
        ++size_;
        return true;
    }

    bool pushBack(int val) {
        int idx = allocateNode(val);
        if (idx == -1) {
            return false;
        }
        pool_[idx].next = -1;
        if (head_ == -1) {
            head_ = idx;
        } else {
            int curr = head_;
            while (pool_[curr].next != -1) {
                curr = pool_[curr].next;
            }
            pool_[curr].next = idx;
        }
        ++size_;
        return true;
    }

    bool insertAt(int pos, int val) {
        if (pos < 0 || pos > size_ || isFull()) {
            return false;
        }
        if (pos == 0) {
            return pushFront(val);
        }
        int idx = allocateNode(val);
        if (idx == -1) {
            return false;
        }
        int prev = head_;
        for (int i = 0; i < pos - 1; ++i) {
            prev = pool_[prev].next;
        }
        pool_[idx].next = pool_[prev].next;
        pool_[prev].next = idx;
        ++size_;
        return true;
    }

    bool removeValue(int val) {
        if (head_ == -1) {
            return false;
        }
        if (pool_[head_].data == val) {
            int target = head_;
            head_ = pool_[head_].next;
            freeNode(target);
            --size_;
            return true;
        }
        int prev = head_;
        while (pool_[prev].next != -1 && pool_[pool_[prev].next].data != val) {
            prev = pool_[prev].next;
        }
        int target = pool_[prev].next;
        if (target == -1) {
            return false;
        }
        pool_[prev].next = pool_[target].next;
        freeNode(target);
        --size_;
        return true;
    }

    std::vector<int> toVector() const {
        std::vector<int> res;
        int curr = head_;
        while (curr != -1) {
            res.push_back(pool_[curr].data);
            curr = pool_[curr].next;
        }
        return res;
    }

private:
    Node pool_[MAX_CAP];
    int head_;
    int freeHead_;
    int size_;

    int allocateNode(int val) {
        if (freeHead_ == -1) {
            return -1;
        }
        int idx = freeHead_;
        freeHead_ = pool_[freeHead_].next;
        pool_[idx].data = val;
        pool_[idx].next = -1;
        return idx;
    }

    void freeNode(int idx) {
        pool_[idx].next = freeHead_;
        freeHead_ = idx;
    }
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
    // Test 1: Chen dau, chen cuoi, chen giua tren mang tinh
    {
        StaticLinkedList<10> list;
        assert(list.pushBack(10));
        assert(list.pushBack(30));
        assert(list.pushFront(5));
        assert(list.insertAt(2, 20)); // [5, 10, 20, 30]

        std::vector<int> output = list.toVector();
        int expArr[] = {5, 10, 20, 30};
        std::vector<int> expected(expArr, expArr + 4);

        std::cout << "Test 1 | Input: pushBack(10,30), pushFront(5), insertAt(2,20) | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
        assert(list.size() == 4);
    }

    // Test 2: Xoa nut va tai su dung o nho trong tu free pool
    {
        StaticLinkedList<4> list;
        assert(list.pushBack(1));
        assert(list.pushBack(2));
        assert(list.pushBack(3));
        assert(list.pushBack(4));
        assert(list.isFull());
        assert(!list.pushBack(5)); // mang da day, phai tra ve false

        assert(list.removeValue(2)); // giai phong 1 slot -> [1, 3, 4]
        assert(!list.isFull());
        assert(list.pushFront(99));  // tai su dung slot vua giai phong -> [99, 1, 3, 4]

        std::vector<int> output = list.toVector();
        int expArr[] = {99, 1, 3, 4};
        std::vector<int> expected(expArr, expArr + 4);

        std::cout << "Test 2 | Input: cap=4 full -> removeValue(2) -> pushFront(99) | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
    }

    // Test 3: Danh sach tinh rong va xoa gia tri khong ton tai
    {
        StaticLinkedList<5> list;
        assert(list.isEmpty());
        assert(!list.removeValue(10));
        assert(!list.insertAt(1, 50));

        assert(list.pushFront(-42));
        assert(list.removeValue(-42));
        assert(list.isEmpty());

        std::vector<int> output = list.toVector();
        std::cout << "Test 3 | Input: empty checks + pushFront(-42) + removeValue(-42) | Output: "
                  << vecToStr(output) << ", size=" << list.size()
                  << " | Expected: [], size=0\n";
        assert(output.empty());
        assert(list.size() == 0);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
