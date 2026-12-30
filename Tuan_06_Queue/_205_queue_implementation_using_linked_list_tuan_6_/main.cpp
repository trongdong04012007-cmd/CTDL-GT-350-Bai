#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// Cai dat Hang doi (Queue) bang Danh sach lien ket don
template <typename T>
class LinkedQueue {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    size_t count;

    void copyFrom(const LinkedQueue& other) {
        Node* cur = other.frontNode;
        while (cur != nullptr) {
            enqueue(cur->data);
            cur = cur->next;
        }
    }

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    LinkedQueue(const LinkedQueue& other)
        : frontNode(nullptr), rearNode(nullptr), count(0) {
        copyFrom(other);
    }

    LinkedQueue& operator=(const LinkedQueue& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~LinkedQueue() {
        clear();
    }

    // Them phan tu vao cuoi hang doi - O(1)
    void enqueue(const T& value) {
        Node* newNode = new Node(value);
        if (rearNode == nullptr) {
            frontNode = newNode;
            rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        ++count;
    }

    // Lay va xoa phan tu o dau hang doi - O(1)
    T dequeue() {
        if (isEmpty()) {
            throw underflow_error("Queue is empty");
        }
        Node* temp = frontNode;
        T value = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        --count;
        return value;
    }

    // Xem phan tu o dau hang doi - O(1)
    const T& front() const {
        if (isEmpty()) {
            throw underflow_error("Queue is empty");
        }
        return frontNode->data;
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    size_t size() const {
        return count;
    }

    void clear() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

int main() {
    // Test 1: Cac thao tac FIFO co ban (enqueue, front, dequeue, size)
    {
        LinkedQueue<int> q;
        q.enqueue(10);
        q.enqueue(20);
        q.enqueue(30);

        int f = q.front();
        size_t szBefore = q.size();
        int d1 = q.dequeue();
        int d2 = q.dequeue();
        int d3 = q.dequeue();

        cout << "Test 1:\n";
        cout << "  Input: enqueue 10, 20, 30\n";
        cout << "  Output: front=" << f << ", size=" << szBefore
             << ", dequeued=[" << d1 << ", " << d2 << ", " << d3
             << "], isEmpty=" << (q.isEmpty() ? "true" : "false") << "\n";
        cout << "  Expected: front=10, size=3, dequeued=[10, 20, 30], isEmpty=true\n";

        assert(f == 10);
        assert(szBefore == 3);
        assert(d1 == 10 && d2 == 20 && d3 == 30);
        assert(q.isEmpty() && q.size() == 0);
    }

    // Test 2: Truong hop bien - hang doi rong va tai su dung sau khi lam rong
    {
        LinkedQueue<int> q;
        bool threwOnDequeue = false;
        try {
            q.dequeue();
        } catch (const underflow_error&) {
            threwOnDequeue = true;
        }

        bool threwOnFront = false;
        try {
            q.front();
        } catch (const underflow_error&) {
            threwOnFront = true;
        }

        // Enqueue -> dequeue het -> enqueue lai de kiem tra rearNode duoc cap nhat dung
        q.enqueue(99);
        assert(q.dequeue() == 99);
        assert(q.isEmpty());
        q.enqueue(-5);
        q.enqueue(42);

        int firstAfterReuse = q.dequeue();
        int secondAfterReuse = q.dequeue();

        cout << "Test 2:\n";
        cout << "  Input: Empty dequeue/front exceptions + reuse after empty (99, then -5, 42)\n";
        cout << "  Output: threwDequeue=" << threwOnDequeue
             << ", threwFront=" << threwOnFront
             << ", reused=[" << firstAfterReuse << ", " << secondAfterReuse << "]\n";
        cout << "  Expected: threwDequeue=1, threwFront=1, reused=[-5, 42]\n";

        assert(threwOnDequeue && threwOnFront);
        assert(firstAfterReuse == -5 && secondAfterReuse == 42);
    }

    // Test 3: Copy constructor, phep gan va kiem thu quy mo lon (1000 phan tu)
    {
        LinkedQueue<int> original;
        for (int i = 0; i < 1000; ++i) {
            original.enqueue(i);
        }

        LinkedQueue<int> copied(original);
        original.dequeue();  // Thay doi original khong duoc anh huong copied

        LinkedQueue<int> assigned;
        assigned.enqueue(777);
        assigned = copied;

        vector<int> outCheck;
        for (int i = 0; i < 1000; ++i) {
            int val = assigned.dequeue();
            assert(val == i);
            if (i < 3) {
                outCheck.push_back(val);
            }
        }

        cout << "Test 3:\n";
        cout << "  Input: 1000 elements, copy constructor + assignment + independence check\n";
        cout << "  Output: original.front()=" << original.front()
             << ", assigned first 3=[" << outCheck[0] << ", " << outCheck[1]
             << ", " << outCheck[2] << "], assigned.isEmpty()="
             << (assigned.isEmpty() ? "true" : "false") << "\n";
        cout << "  Expected: original.front()=1, assigned first 3=[0, 1, 2], assigned.isEmpty()=true\n";

        assert(original.front() == 1);
        assert(copied.front() == 0);
        assert(assigned.isEmpty());
    }

    cout << "All tests passed!\n";
    return 0;
}
