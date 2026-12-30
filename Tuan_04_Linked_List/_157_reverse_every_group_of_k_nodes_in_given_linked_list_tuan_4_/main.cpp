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

// Dao nguoc tung nhom k nut trong danh sach lien ket (nhom cuoi it hon k nut van dao nguoc)
Node* reverseInGroups(Node* head, int k) {
    if (head == nullptr || k <= 1) {
        return head;
    }

    Node dummy(0);
    dummy.next = head;
    Node* prevGroupTail = &dummy;
    Node* curr = head;

    while (curr != nullptr) {
        Node* groupStart = curr;
        Node* prev = nullptr;
        int count = 0;

        // Dao nguoc toi da k nut trong nhom hien tai
        while (curr != nullptr && count < k) {
            Node* nextTemp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextTemp;
            ++count;
        }

        // Noi nhom vua dao nguoc (dau la prev, duoi la groupStart) vao danh sach
        prevGroupTail->next = prev;
        groupStart->next = curr;
        prevGroupTail = groupStart;
    }

    return dummy.next;
}

void runTest(int testId, const int* input, int n, int k, const int* expected) {
    Node* head = buildList(input, n);
    head = reverseInGroups(head, k);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: List = ";
    printArray(input, n);
    std::cout << ", k = " << k << "\nOutput: ";
    printList(head);
    std::cout << "\nExpected: ";
    printArray(expected, n);
    std::cout << "\n\n";

    assert(equalsArray(head, expected, n));
    freeList(head);
}

int main() {
    // Test 1: So nut khong chia het cho k (nhom cuoi con it hon k nut van dao nguoc)
    int a1[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int e1[] = {3, 2, 1, 6, 5, 4, 8, 7};
    runTest(1, a1, 8, 3, e1);

    // Test 2: So nut chia het cho k
    int a2[] = {1, 2, 3, 4, 5, 6};
    int e2[] = {2, 1, 4, 3, 6, 5};
    runTest(2, a2, 6, 2, e2);

    // Test 3: k = 1
    int a3[] = {10, 20, 30};
    int e3[] = {10, 20, 30};
    runTest(3, a3, 3, 1, e3);

    // Test 4: k lon hon do dai danh sach, co so am va trung lap
    int a4[] = {-1, 0, -1, 5};
    int e4[] = {5, -1, 0, -1};
    runTest(4, a4, 4, 10, e4);

    // Test 5: Danh sach rong
    runTest(5, nullptr, 0, 3, nullptr);

    std::cout << "All tests passed!\n";
    return 0;
}
