#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Tao danh sach lien ket tu vector gia tri
Node* buildList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < vals.size(); ++i) {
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

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

// Tim nut thu k tu cuoi danh sach (1-based). Tra ve nullptr neu k khong hop le
Node* findKthFromEnd(Node* head, int k) {
    if (head == nullptr || k <= 0) {
        return nullptr;
    }

    Node* fast = head;
    Node* slow = head;

    // Cho con tro fast di truoc k buoc
    for (int i = 0; i < k; ++i) {
        if (fast == nullptr) {
            return nullptr; // k lon hon so luong nut trong danh sach
        }
        fast = fast->next;
    }

    // Di chuyen dong thoi ca fast va slow cho den khi fast cham cuoi danh sach
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }

    return slow;
}

void runTest(int testId, const std::vector<int>& input, int k, bool expectFound, int expectedVal) {
    Node* head = buildList(input);
    Node* res = findKthFromEnd(head, k);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: List = ";
    printVector(input);
    std::cout << ", k = " << k << "\nOutput: ";
    if (res != nullptr) {
        std::cout << res->data;
    } else {
        std::cout << "nullptr";
    }
    std::cout << "\nExpected: ";
    if (expectFound) {
        std::cout << expectedVal;
    } else {
        std::cout << "nullptr";
    }
    std::cout << "\n\n";

    if (expectFound) {
        assert(res != nullptr);
        assert(res->data == expectedVal);
    } else {
        assert(res == nullptr);
    }

    freeList(head);
}

int main() {
    // Test 1: Tim phan tu thu k trong danh sach thong thuong
    runTest(1, {1, 2, 3, 4, 5}, 3, true, 3);

    // Test 2: Tim phan tu cuoi cung (k = 1) va phan tu dau tien (k = do dai)
    runTest(2, {-10, 0, 25, 25}, 1, true, 25);
    runTest(3, {-10, 0, 25, 25}, 4, true, -10);

    // Test 4: Truong hop bien: k vuot qua do dai danh sach hoac danh sach rong
    runTest(4, {1, 2, 3}, 5, false, 0);
    runTest(5, {}, 1, false, 0);

    std::cout << "All tests passed!\n";
    return 0;
}
