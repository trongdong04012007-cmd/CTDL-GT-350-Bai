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

// Dao nguoc danh sach lien ket bang phuong phap de quy (Recursive)
Node* reverseRecursive(Node* head) {
    // Truong hop co so: danh sach rong hoac chi co 1 nut
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    // De quy dao nguoc phan con lai bat dau tu head->next
    Node* newHead = reverseRecursive(head->next);

    // Cho nut ke tiep tro nguoc lai ve head va ngat lien ket cu cua head
    head->next->next = head;
    head->next = nullptr;

    return newHead;
}

void runTest(int testId, const int* input, int n, const int* expected) {
    Node* head = buildList(input, n);
    head = reverseRecursive(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(input, n);
    std::cout << "\nOutput: ";
    printList(head);
    std::cout << "\nExpected: ";
    printArray(expected, n);
    std::cout << "\n\n";

    assert(equalsArray(head, expected, n));
    freeList(head);
}

int main() {
    // Test 1: Danh sach nhieu phan tu co ban
    int a1[] = {1, 2, 3, 4, 5};
    int e1[] = {5, 4, 3, 2, 1};
    runTest(1, a1, 5, e1);

    // Test 2: Danh sach chi co 1 phan tu
    int a2[] = {99};
    int e2[] = {99};
    runTest(2, a2, 1, e2);

    // Test 3: Danh sach rong
    runTest(3, nullptr, 0, nullptr);

    // Test 4: Danh sach co so am va gia tri trung lap
    int a4[] = {-10, 20, 20, -30};
    int e4[] = {-30, 20, 20, -10};
    runTest(4, a4, 4, e4);

    std::cout << "All tests passed!\n";
    return 0;
}
