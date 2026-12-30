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

// Chuyen danh sach lien ket thanh vector
std::vector<int> toVector(const Node* head) {
    std::vector<int> res;
    while (head != nullptr) {
        res.push_back(head->data);
        head = head->next;
    }
    return res;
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

// Dao nguoc danh sach lien ket bang phuong phap lap (Iterative)
Node* reverseIterative(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr) {
        Node* nextTemp = curr->next; // Luu lai nut ke tiep truoc khi be con tro
        curr->next = prev;           // Dao chieu lien ket ve nut truoc do
        prev = curr;                 // Dich prev len curr
        curr = nextTemp;             // Dich curr sang nut ke tiep
    }

    return prev;
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    Node* head = buildList(input);
    head = reverseIterative(head);
    std::vector<int> output = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printVector(input);
    std::cout << "\nOutput: ";
    printVector(output);
    std::cout << "\nExpected: ";
    printVector(expected);
    std::cout << "\n\n";

    assert(output == expected);
    freeList(head);
}

int main() {
    // Test 1: Danh sach nhieu phan tu co ban
    runTest(1, {1, 2, 3, 4, 5, 6}, {6, 5, 4, 3, 2, 1});

    // Test 2: Danh sach chi co 1 phan tu
    runTest(2, {42}, {42});

    // Test 3: Danh sach rong
    runTest(3, {}, {});

    // Test 4: Danh sach co so am va gia tri trung lap
    runTest(4, {-5, 0, -5, 10}, {10, -5, 0, -5});

    std::cout << "All tests passed!\n";
    return 0;
}
