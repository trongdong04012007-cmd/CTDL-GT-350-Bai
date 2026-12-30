#include <cassert>
#include <iostream>
#include <vector>

// Cau truc mot node trong danh sach lien ket don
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

// Chuyen danh sach lien ket ve vector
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
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Tach cac node chan ra truoc cac node le, giu nguyen thu tu tuong doi
Node* separateOddAndEven(Node* head) {
    Node evenDummy(0);
    Node oddDummy(0);
    Node* evenTail = &evenDummy;
    Node* oddTail = &oddDummy;

    Node* curr = head;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        curr->next = nullptr;

        // Dung phep chia du == 0 de xu ly chinh xac ca so am
        if (curr->data % 2 == 0) {
            evenTail->next = curr;
            evenTail = curr;
        } else {
            oddTail->next = curr;
            oddTail = curr;
        }
        curr = nextNode;
    }

    // Noi duoi danh sach chan vao dau danh sach le
    evenTail->next = oddDummy.next;
    return evenDummy.next;
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    Node* head = buildList(input);
    head = separateOddAndEven(head);
    std::vector<int> output = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
    freeList(head);
}

int main() {
    // Test 1: Xen ke chan va le
    runTest(1, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, {2, 4, 6, 8, 10, 1, 3, 5, 7, 9});

    // Test 2: Chi toan so chan / chi toan so le
    runTest(2, {2, 4, 6, 8}, {2, 4, 6, 8});
    runTest(3, {1, 3, 5, 7}, {1, 3, 5, 7});

    // Test 3: Truong hop bien (rong va 1 phan tu)
    runTest(4, {}, {});
    runTest(5, {11}, {11});

    // Test 4: Co so am va so 0
    runTest(6, {-3, -2, 0, 5, -4, 7, -1}, {-2, 0, -4, -3, 5, 7, -1});

    std::cout << "All tests passed!\n";
    return 0;
}
