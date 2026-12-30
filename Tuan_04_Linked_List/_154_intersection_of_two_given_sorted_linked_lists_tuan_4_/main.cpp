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

void printArray(const int* arr, int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[i];
    }
    std::cout << "]";
}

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

// Tim giao cua hai danh sach lien ket da sap xep tang dan
Node* sortedIntersect(const Node* a, const Node* b) {
    Node dummy(0);
    Node* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (a->data == b->data) {
            // Ca hai danh sach cung co gia tri nay -> them vao ket qua
            tail->next = new Node(a->data);
            tail = tail->next;
            a = a->next;
            b = b->next;
        } else if (a->data < b->data) {
            a = a->next;
        } else {
            b = b->next;
        }
    }

    return dummy.next;
}

void runTest(int testId, const int* v1, int n1, const int* v2, int n2,
             const int* expected, int nExp) {
    Node* a = buildList(v1, n1);
    Node* b = buildList(v2, n2);

    Node* inter = sortedIntersect(a, b);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: List1 = ";
    printArray(v1, n1);
    std::cout << ", List2 = ";
    printArray(v2, n2);
    std::cout << "\nOutput: ";
    printList(inter);
    std::cout << "\nExpected: ";
    printArray(expected, nExp);
    std::cout << "\n\n";

    assert(equalsArray(inter, expected, nExp));

    freeList(a);
    freeList(b);
    freeList(inter);
}

int main() {
    // Test 1: Giao thong thuong giua hai danh sach da sap xep
    int a1[] = {1, 2, 3, 4, 6};
    int b1[] = {2, 4, 6, 8};
    int e1[] = {2, 4, 6};
    runTest(1, a1, 5, b1, 4, e1, 3);

    // Test 2: Co phan tu am va phan tu trung lap
    int a2[] = {-10, -3, 0, 2, 2, 5};
    int b2[] = {-3, 2, 2, 2, 9};
    int e2[] = {-3, 2, 2};
    runTest(2, a2, 6, b2, 5, e2, 3);

    // Test 3: Hai danh sach khong co phan tu chung
    int a3[] = {1, 3, 5};
    int b3[] = {2, 4, 6};
    runTest(3, a3, 3, b3, 3, nullptr, 0);

    // Test 4: Mot danh sach rong
    int b4[] = {1, 2, 3};
    runTest(4, nullptr, 0, b4, 3, nullptr, 0);

    std::cout << "All tests passed!\n";
    return 0;
}
