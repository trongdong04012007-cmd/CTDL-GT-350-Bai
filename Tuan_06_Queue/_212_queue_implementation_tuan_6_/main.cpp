#include <cassert>
#include <iostream>
#include <vector>

// Cai dat cau truc du lieu Hang doi vong (Circular Queue) dung mang dong
class CircularQueue {
private:
    std::vector<int> data;
    int head;
    int tail;
    int count;
    int cap;

public:
    explicit CircularQueue(int capacity)
        : data(capacity > 0 ? capacity : 1, 0),
          head(0),
          tail(0),
          count(0),
          cap(capacity > 0 ? capacity : 1) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == cap;
    }

    int size() const {
        return count;
    }

    int capacity() const {
        return cap;
    }

    // Them phan tu vao cuoi hang doi (O(1))
    bool enqueue(int value) {
        if (isFull()) {
            return false;
        }
        data[tail] = value;
        tail = (tail + 1) % cap;
        ++count;
        return true;
    }

    // Lay va xoa phan tu o dau hang doi (O(1))
    bool dequeue(int& outValue) {
        if (isEmpty()) {
            return false;
        }
        outValue = data[head];
        head = (head + 1) % cap;
        --count;
        return true;
    }

    // Xem phan tu o dau hang doi ma khong xoa (O(1))
    bool peek(int& outValue) const {
        if (isEmpty()) {
            return false;
        }
        outValue = data[head];
        return true;
    }
};

int main() {
    // Test 1: Cac thao tac FIFO co ban (enqueue, peek, dequeue, size)
    {
        CircularQueue q(4);
        assert(q.isEmpty());
        assert(q.enqueue(10));
        assert(q.enqueue(20));
        assert(q.enqueue(30));

        int frontVal = -1;
        assert(q.peek(frontVal) && frontVal == 10);
        assert(q.size() == 3);

        int popped1 = -1, popped2 = -1;
        assert(q.dequeue(popped1) && popped1 == 10);
        assert(q.dequeue(popped2) && popped2 == 20);
        assert(q.peek(frontVal) && frontVal == 30);
        assert(q.size() == 1);

        std::cout << "Test 1: Basic FIFO enqueue/peek/dequeue\n";
        std::cout << "Output: dequeued (" << popped1 << ", " << popped2 << "), front = " << frontVal << "\n";
        std::cout << "Expected: dequeued (10, 20), front = 30\n\n";
    }

    // Test 2: Kiem tra xoay vong mang (wrap-around) va tran hang doi (overflow)
    {
        CircularQueue q(3);
        assert(q.enqueue(1));
        assert(q.enqueue(2));
        assert(q.enqueue(3));
        assert(q.isFull());
        assert(!q.enqueue(4)); // Hang doi day -> tra ve false

        int val = -1;
        assert(q.dequeue(val) && val == 1);
        assert(q.dequeue(val) && val == 2);
        // Luc nay chi so tail quay vong ve dau mang
        assert(q.enqueue(4));
        assert(q.enqueue(5));
        assert(q.isFull());

        std::vector<int> result;
        while (!q.isEmpty()) {
            assert(q.dequeue(val));
            result.push_back(val);
        }
        std::vector<int> expected = {3, 4, 5};
        assert(result == expected);

        std::cout << "Test 2: Circular wrap-around & overflow check\n";
        std::cout << "Output: [3, 4, 5], Expected: [3, 4, 5]\n\n";
    }

    // Test 3: Truong hop bien suc chua = 1 va lay phan tu khi rong (underflow)
    {
        CircularQueue q(1);
        int val = -1;
        assert(!q.dequeue(val));
        assert(!q.peek(val));

        assert(q.enqueue(99));
        assert(q.isFull());
        assert(!q.enqueue(100));
        assert(q.dequeue(val) && val == 99);
        assert(q.isEmpty());
        assert(!q.dequeue(val));

        std::cout << "Test 3: Capacity=1 & empty underflow\n";
        std::cout << "Output: underflow rejected, single element = " << val << "\n";
        std::cout << "Expected: underflow rejected, single element = 99\n\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}
