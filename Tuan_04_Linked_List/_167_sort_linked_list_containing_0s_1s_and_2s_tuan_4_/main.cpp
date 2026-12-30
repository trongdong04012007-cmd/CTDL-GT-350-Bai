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

// Sap xep danh sach lien ket chi chua 0, 1, 2 bang cach doi lien ket con tro
// Giu nguyen thu tu tuong doi (stable) va khong sua gia tri data ben trong node
Node* sort012(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    // 3 danh sach phu dung node gia (dummy) cho cac gia tri 0, 1, 2
    Node zeroDummy(0), oneDummy(0), twoDummy(0);
    Node* zeroTail = &zeroDummy;
    Node* oneTail = &oneDummy;
    Node* twoTail = &twoDummy;

    Node* curr = head;
    while (curr != nullptr) {
        Node* nxt = curr->next;
        curr->next = nullptr; // Ngat lien ket cu de tranh vong lap

        if (curr->data == 0) {
            zeroTail->next = curr;
            zeroTail = curr;
        } else if (curr->data == 1) {
            oneTail->next = curr;
            oneTail = curr;
        } else {
            twoTail->next = curr;
            twoTail = curr;
        }
        curr = nxt;
    }

    // Noi 3 danh sach lai: 0 -> 1 -> 2 (xu ly truong hop thieu nhom 1 hoac 0)
    zeroTail->next = (oneDummy.next != nullptr) ? oneDummy.next : twoDummy.next;
    oneTail->next = twoDummy.next;

    return zeroDummy.next;
}

void runTest(int testId,
             const std::vector<int>& vals,
             const std::vector<int>& expected) {
    Node* head = createList(vals);
    head = sort012(head);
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
    // Test 1: Day du 0, 1, 2 xen ke
    runTest(1, {0, 1, 2, 2, 1, 0, 0, 2, 0, 1, 1, 0}, {0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2});

    // Test 2: Thieu nhom o giua (chi co 2 va 0)
    runTest(2, {2, 0, 2, 0, 2}, {0, 0, 2, 2, 2});

    // Test 3: Da sap xep nguoc hoan toan
    runTest(3, {2, 2, 1, 1, 0, 0}, {0, 0, 1, 1, 2, 2});

    // Test 4: Truong hop bien (rong, 1 phan tu, chi toan mot gia tri)
    runTest(4, {}, {});
    runTest(5, {1}, {1});
    runTest(6, {2, 2, 2}, {2, 2, 2});

    std::cout << "All tests passed!\n";
    return 0;
}
