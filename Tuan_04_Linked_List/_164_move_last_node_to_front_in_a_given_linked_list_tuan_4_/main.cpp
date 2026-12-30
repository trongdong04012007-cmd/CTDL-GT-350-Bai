#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

Node* createList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (std::size_t i = 0; i < vals.size(); ++i) {
        tail->next = new Node(vals[i]);
        tail = tail->next;
    }
    return dummy.next;
}

std::vector<int> toVector(const Node* head) {
    std::vector<int> res;
    while (head != nullptr) {
        res.push_back(head->data);
        head = head->next;
    }
    return res;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// Chuyen node cuoi cung len dau danh sach lien ket
Node* moveLastToFront(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    Node* prev = nullptr;
    Node* last = head;

    // Tim node ke cuoi (prev) va node cuoi (last)
    while (last->next != nullptr) {
        prev = last;
        last = last->next;
    }

    // Ngat lien ket node cuoi va dua len dau
    prev->next = nullptr;
    last->next = head;
    head = last;

    return head;
}

void runTest(int testId,
             const std::vector<int>& vals,
             const std::vector<int>& expected) {
    Node* head = createList(vals);
    head = moveLastToFront(head);
    std::vector<int> actual = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(vals);
    std::cout << "\n  Output  : ";
    printVector(actual);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(actual == expected);
    freeList(head);
}

int main() {
    // Test 1: Danh sach nhieu phan tu
    runTest(1, {1, 2, 3, 4, 5}, {5, 1, 2, 3, 4});

    // Test 2: Danh sach 2 phan tu
    runTest(2, {10, 20}, {20, 10});

    // Test 3: Truong hop bien (1 phan tu va danh sach rong)
    runTest(3, {99}, {99});
    runTest(4, {}, {});

    std::cout << "All tests passed!\n";
    return 0;
}
