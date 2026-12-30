#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

Node* buildList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < vals.size(); ++i) {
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

void freeList(Node*& head) {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

std::string formatVector(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << " -> ";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

// Tach danh sach nguon thanh 2 danh sach chua cac phan tu xen ke (giu nguyen thu tu)
void alternatingSplit(Node* source, Node*& firstRef, Node*& secondRef) {
    Node dummyA(0);
    Node dummyB(0);
    Node* tailA = &dummyA;
    Node* tailB = &dummyB;

    Node* curr = source;
    bool takeFirst = true;

    while (curr != nullptr) {
        Node* nextNode = curr->next;
        curr->next = nullptr;
        if (takeFirst) {
            tailA->next = curr;
            tailA = tailA->next;
        } else {
            tailB->next = curr;
            tailB = tailB->next;
        }
        takeFirst = !takeFirst;
        curr = nextNode;
    }

    firstRef = dummyA.next;
    secondRef = dummyB.next;
}

int main() {
    // Test 1: Danh sach co so phan tu le (5 phan tu)
    {
        std::vector<int> input = {1, 2, 3, 4, 5};
        Node* source = buildList(input);
        Node* listA = nullptr;
        Node* listB = nullptr;
        alternatingSplit(source, listA, listB);

        std::vector<int> outA = toVector(listA);
        std::vector<int> outB = toVector(listB);
        std::vector<int> expA = {1, 3, 5};
        std::vector<int> expB = {2, 4};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : " << formatVector(input) << "\n";
        std::cout << "  Output  : listA=" << formatVector(outA)
                  << ", listB=" << formatVector(outB) << "\n";
        std::cout << "  Expected: listA=" << formatVector(expA)
                  << ", listB=" << formatVector(expB) << "\n";

        assert(outA == expA);
        assert(outB == expB);
        freeList(listA);
        freeList(listB);
    }

    // Test 2: Danh sach co so phan tu chan va gia tri lap
    {
        std::vector<int> input = {10, 20, 10, 20, 10, 20};
        Node* source = buildList(input);
        Node* listA = nullptr;
        Node* listB = nullptr;
        alternatingSplit(source, listA, listB);

        std::vector<int> outA = toVector(listA);
        std::vector<int> outB = toVector(listB);
        std::vector<int> expA = {10, 10, 10};
        std::vector<int> expB = {20, 20, 20};

        std::cout << "Test 2:\n";
        std::cout << "  Input   : " << formatVector(input) << "\n";
        std::cout << "  Output  : listA=" << formatVector(outA)
                  << ", listB=" << formatVector(outB) << "\n";
        std::cout << "  Expected: listA=" << formatVector(expA)
                  << ", listB=" << formatVector(expB) << "\n";

        assert(outA == expA);
        assert(outB == expB);
        freeList(listA);
        freeList(listB);
    }

    // Test 3: Truong hop bien (danh sach rong va danh sach 1 phan tu)
    {
        std::vector<int> inEmpty;
        Node* srcEmpty = buildList(inEmpty);
        Node* a1 = nullptr;
        Node* b1 = nullptr;
        alternatingSplit(srcEmpty, a1, b1);

        std::vector<int> inOne = {-7};
        Node* srcOne = buildList(inOne);
        Node* a2 = nullptr;
        Node* b2 = nullptr;
        alternatingSplit(srcOne, a2, b2);

        std::vector<int> outA1 = toVector(a1);
        std::vector<int> outB1 = toVector(b1);
        std::vector<int> outA2 = toVector(a2);
        std::vector<int> outB2 = toVector(b2);

        std::cout << "Test 3:\n";
        std::cout << "  Input   : [] and [-7]\n";
        std::cout << "  Output  : (" << formatVector(outA1) << ", " << formatVector(outB1)
                  << ") and (" << formatVector(outA2) << ", " << formatVector(outB2) << ")\n";
        std::cout << "  Expected: ([], []) and ([-7], [])\n";

        assert(outA1.empty() && outB1.empty());
        assert(outA2 == inOne && outB2.empty());
        freeList(a1);
        freeList(b1);
        freeList(a2);
        freeList(b2);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
