#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Xay dung danh sach lien ket don tu vector gia tri
Node* buildList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < vals.size(); ++i) {
        tail->next = new Node(vals[i]);
        tail = tail->next;
    }
    return dummy.next;
}

// Chuyen danh sach lien ket sang vector de so sanh
std::vector<int> toVector(const Node* head) {
    std::vector<int> res;
    while (head != nullptr) {
        res.push_back(head->data);
        head = head->next;
    }
    return res;
}

// Giai phong bo nho toan bo danh sach
void freeList(Node*& head) {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << v[i];
    }
    std::cout << "]";
}

// Thao tac Pop: lay gia tri node dau, xoa node dau va cap nhat head
int pop(Node*& head) {
    if (head == nullptr) {
        throw std::runtime_error("Cannot pop from an empty list");
    }
    Node* oldHead = head;
    int value = oldHead->data;
    head = head->next;
    delete oldHead;
    return value;
}

int main() {
    // Test 1: Pop phan tu dau tien cua danh sach co nhieu phan tu
    {
        std::vector<int> input = {10, 20, 30, 40};
        Node* head = buildList(input);
        int popped = pop(head);
        std::vector<int> remaining = toVector(head);
        std::vector<int> expectedRemaining = {20, 30, 40};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : popped=" << popped << ", list="; printVector(remaining); std::cout << "\n";
        std::cout << "  Expected: popped=10, list="; printVector(expectedRemaining); std::cout << "\n";

        assert(popped == 10);
        assert(remaining == expectedRemaining);
        freeList(head);
    }

    // Test 2: Pop danh sach chi co 1 phan tu (danh sach tro thanh rong)
    {
        std::vector<int> input = {-5};
        Node* head = buildList(input);
        int popped = pop(head);
        std::vector<int> remaining = toVector(head);
        std::vector<int> expectedRemaining;

        std::cout << "Test 2:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : popped=" << popped << ", list="; printVector(remaining); std::cout << "\n";
        std::cout << "  Expected: popped=-5, list="; printVector(expectedRemaining); std::cout << "\n";

        assert(popped == -5);
        assert(head == nullptr);
        assert(remaining == expectedRemaining);
        freeList(head);
    }

    // Test 3: Pop lien tiep nhieu lan va kiem tra truong hop danh sach rong
    {
        std::vector<int> input = {1, 2};
        Node* head = buildList(input);
        int p1 = pop(head);
        int p2 = pop(head);
        bool caughtEmptyError = false;
        try {
            pop(head);
        } catch (const std::runtime_error&) {
            caughtEmptyError = true;
        }

        std::cout << "Test 3:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << " (pop 3 times)\n";
        std::cout << "  Output  : p1=" << p1 << ", p2=" << p2
                  << ", emptyException=" << (caughtEmptyError ? "true" : "false") << "\n";
        std::cout << "  Expected: p1=1, p2=2, emptyException=true\n";

        assert(p1 == 1 && p2 == 2);
        assert(head == nullptr);
        assert(caughtEmptyError);
        freeList(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
