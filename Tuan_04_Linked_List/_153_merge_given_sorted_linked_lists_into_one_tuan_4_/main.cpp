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

void printArray(const int* arr, int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[i];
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

// Tron hai danh sach lien ket da sap xep tang dan thanh mot danh sach (in-place)
Node* mergeTwoSorted(Node* a, Node* b) {
    Node dummy(0);
    Node* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (a->data <= b->data) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    // Noi phan con lai cua danh sach chua ket thuc
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
}

// Tron k danh sach lien ket da sap xep bang phuong phap chia de tri
Node* mergeKLists(Node* lists[], int k) {
    if (k <= 0) return nullptr;
    int last = k - 1;

    while (last > 0) {
        int i = 0;
        int j = last;
        while (i < j) {
            lists[i] = mergeTwoSorted(lists[i], lists[j]);
            ++i;
            --j;
            if (i >= j) {
                last = j;
            }
        }
    }
    return lists[0];
}

void runTest(int testId, Node* lists[], int k, const int* expected, int nExp) {
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: [";
    for (int i = 0; i < k; ++i) {
        if (i > 0) std::cout << ", ";
        printList(lists[i]);
    }
    std::cout << "]\n";

    Node* merged = mergeKLists(lists, k);

    std::cout << "Output: ";
    printList(merged);
    std::cout << "\nExpected: ";
    printArray(expected, nExp);
    std::cout << "\n\n";

    assert(equalsArray(merged, expected, nExp));
    freeList(merged);
}

int main() {
    // Test 1: Tron 2 danh sach da sap xep
    int a1[] = {1, 3, 5};
    int b1[] = {2, 4, 6};
    int e1[] = {1, 2, 3, 4, 5, 6};
    Node* t1[] = {buildList(a1, 3), buildList(b1, 3)};
    runTest(1, t1, 2, e1, 6);

    // Test 2: Tron 3 danh sach co so am, trung lap va danh sach rong
    int a2[] = {-5, 1, 7};
    int c2[] = {-5, 0, 7, 10};
    int e2[] = {-5, -5, 0, 1, 7, 7, 10};
    Node* t2[] = {buildList(a2, 3), nullptr, buildList(c2, 4)};
    runTest(2, t2, 3, e2, 7);

    // Test 3: Tat ca danh sach deu rong
    Node* t3[] = {nullptr, nullptr};
    runTest(3, t3, 2, nullptr, 0);

    // Test 4: Chi co 1 danh sach voi 1 phan tu
    int a4[] = {42};
    int e4[] = {42};
    Node* t4[] = {buildList(a4, 1)};
    runTest(4, t4, 1, e4, 1);

    std::cout << "All tests passed!\n";
    return 0;
}
