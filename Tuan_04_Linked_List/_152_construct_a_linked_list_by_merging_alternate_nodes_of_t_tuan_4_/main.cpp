#include <iostream>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Tao danh sach lien ket tu mang gia tri
Node* buildList(const int* vals, int n) {
    Node dummy(0);
    Node* tail = &dummy;
    for (int i = 0; i < n; ++i) {
        tail->next = new Node(vals[i]);
        tail = tail->next;
    }
    return dummy.next;
}

// Giai phong bo nho danh sach lien ket
void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// In mang dang [a, b, c]
void printArray(const int* arr, int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[i];
    }
    std::cout << "]";
}

// In danh sach lien ket dang [a, b, c]
void printList(const Node* head) {
    std::cout << "[";
    bool first = true;
    while (head != nullptr) {
        if (!first) std::cout << ", ";
        std::cout << head->data;
        first = false;
        head = head->next;
    }
    std::cout << "]";
}

// Kiem tra danh sach lien ket co khop mang ky vong hay khong
bool equalsArray(const Node* head, const int* expected, int n) {
    for (int i = 0; i < n; ++i) {
        if (head == nullptr || head->data != expected[i]) {
            return false;
        }
        head = head->next;
    }
    return head == nullptr;
}

// Ghep xen ke cac node cua hai danh sach a va b tao thanh danh sach moi
Node* mergeAlternate(const Node* a, const Node* b) {
    Node dummy(0);
    Node* tail = &dummy;

    while (a != nullptr || b != nullptr) {
        // Lay mot node tu danh sach thu nhat neu con
        if (a != nullptr) {
            tail->next = new Node(a->data);
            tail = tail->next;
            a = a->next;
        }
        // Lay mot node tu danh sach thu hai neu con
        if (b != nullptr) {
            tail->next = new Node(b->data);
            tail = tail->next;
            b = b->next;
        }
    }

    return dummy.next;
}

void runTest(int testId, const int* v1, int n1, const int* v2, int n2,
             const int* expected, int nExp) {
    Node* a = buildList(v1, n1);
    Node* b = buildList(v2, n2);

    Node* merged = mergeAlternate(a, b);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: List1 = ";
    printArray(v1, n1);
    std::cout << ", List2 = ";
    printArray(v2, n2);
    std::cout << "\nOutput: ";
    printList(merged);
    std::cout << "\nExpected: ";
    printArray(expected, nExp);
    std::cout << "\n\n";

    assert(equalsArray(merged, expected, nExp));

    freeList(a);
    freeList(b);
    freeList(merged);
}

int main() {
    // Test 1: Hai danh sach co do dai bang nhau
    int a1[] = {1, 2, 3};
    int b1[] = {7, 13, 1};
    int e1[] = {1, 7, 2, 13, 3, 1};
    runTest(1, a1, 3, b1, 3, e1, 6);

    // Test 2: Hai danh sach co do dai khac nhau (danh sach 2 dai hon, co so am va trung lap)
    int a2[] = {-5, 0};
    int b2[] = {10, 10, 20, 30};
    int e2[] = {-5, 10, 0, 10, 20, 30};
    runTest(2, a2, 2, b2, 4, e2, 6);

    // Test 3: Mot danh sach rong va mot danh sach khac rong
    int b3[] = {4, 5, 6};
    int e3[] = {4, 5, 6};
    runTest(3, nullptr, 0, b3, 3, e3, 3);

    // Test 4: Ca hai danh sach deu rong
    runTest(4, nullptr, 0, nullptr, 0, nullptr, 0);

    std::cout << "All tests passed!\n";
    return 0;
}
