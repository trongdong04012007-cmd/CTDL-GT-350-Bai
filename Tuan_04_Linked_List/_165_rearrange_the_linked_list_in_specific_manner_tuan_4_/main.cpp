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

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr != nullptr) {
        Node* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

// Sap xep lai danh sach theo dang xen ke hai dau: L0 -> Ln -> L1 -> Ln-1 -> L2 -> ...
Node* rearrangeFold(Node* head) {
    if (head == nullptr || head->next == nullptr || head->next->next == nullptr) {
        return head;
    }

    // Buoc 1: Tim diem giua danh sach bang slow/fast pointer
    Node* slow = head;
    Node* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Buoc 2: Tach nua sau va dao nguoc nua sau
    Node* second = reverseList(slow->next);
    slow->next = nullptr;

    // Buoc 3: Tron xen ke nua dau va nua sau da dao nguoc
    Node* first = head;
    while (second != nullptr) {
        Node* nextFirst = first->next;
        Node* nextSecond = second->next;

        first->next = second;
        second->next = nextFirst;

        first = nextFirst;
        second = nextSecond;
    }

    return head;
}

void runTest(int testId,
             const std::vector<int>& vals,
             const std::vector<int>& expected) {
    Node* head = createList(vals);
    head = rearrangeFold(head);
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
    // Test 1: Do dai chan
    runTest(1, {1, 2, 3, 4, 5, 6}, {1, 6, 2, 5, 3, 4});

    // Test 2: Do dai le
    runTest(2, {1, 2, 3, 4, 5}, {1, 5, 2, 4, 3});

    // Test 3: Truong hop bien (rong, 1 phan tu, 2 phan tu)
    runTest(3, {}, {});
    runTest(4, {7}, {7});
    runTest(5, {10, 20}, {10, 20});

    std::cout << "All tests passed!\n";
    return 0;
}
