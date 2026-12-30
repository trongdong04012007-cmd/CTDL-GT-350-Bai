#include <cassert>
#include <iostream>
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

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << v[i];
    }
    std::cout << "]";
}

// Tach danh sach thanh hai nua front va back; neu le thi front nhieu hon 1 node
void frontBackSplit(Node* source, Node*& frontRef, Node*& backRef) {
    if (source == nullptr || source->next == nullptr) {
        frontRef = source;
        backRef = nullptr;
        return;
    }

    Node* slow = source;
    Node* fast = source->next;

    // Di chuyen fast 2 buoc, slow 1 buoc
    while (fast != nullptr) {
        fast = fast->next;
        if (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    frontRef = source;
    backRef = slow->next;
    slow->next = nullptr;
}

int main() {
    // Test 1: So luong phan tu le (5 phan tu)
    {
        std::vector<int> input = {2, 3, 5, 7, 11};
        Node* head = buildList(input);
        Node* front = nullptr;
        Node* back = nullptr;
        frontBackSplit(head, front, back);

        std::vector<int> outFront = toVector(front);
        std::vector<int> outBack = toVector(back);
        std::vector<int> expFront = {2, 3, 5};
        std::vector<int> expBack = {7, 11};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : front="; printVector(outFront); std::cout << ", back="; printVector(outBack); std::cout << "\n";
        std::cout << "  Expected: front="; printVector(expFront); std::cout << ", back="; printVector(expBack); std::cout << "\n";

        assert(outFront == expFront);
        assert(outBack == expBack);
        freeList(front);
        freeList(back);
    }

    // Test 2: So luong phan tu chan (4 phan tu)
    {
        std::vector<int> input = {1, 2, 3, 4};
        Node* head = buildList(input);
        Node* front = nullptr;
        Node* back = nullptr;
        frontBackSplit(head, front, back);

        std::vector<int> outFront = toVector(front);
        std::vector<int> outBack = toVector(back);
        std::vector<int> expFront = {1, 2};
        std::vector<int> expBack = {3, 4};

        std::cout << "Test 2:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : front="; printVector(outFront); std::cout << ", back="; printVector(outBack); std::cout << "\n";
        std::cout << "  Expected: front="; printVector(expFront); std::cout << ", back="; printVector(expBack); std::cout << "\n";

        assert(outFront == expFront);
        assert(outBack == expBack);
        freeList(front);
        freeList(back);
    }

    // Test 3: Truong hop bien (danh sach rong va danh sach 1 phan tu)
    {
        std::vector<int> inputEmpty;
        Node* headEmpty = buildList(inputEmpty);
        Node* f1 = nullptr;
        Node* b1 = nullptr;
        frontBackSplit(headEmpty, f1, b1);

        std::vector<int> inputOne = {99};
        Node* headOne = buildList(inputOne);
        Node* f2 = nullptr;
        Node* b2 = nullptr;
        frontBackSplit(headOne, f2, b2);

        std::vector<int> outF1 = toVector(f1);
        std::vector<int> outB1 = toVector(b1);
        std::vector<int> outF2 = toVector(f2);
        std::vector<int> outB2 = toVector(b2);

        std::cout << "Test 3:\n";
        std::cout << "  Input   : [] and [99]\n";
        std::cout << "  Output  : ("; printVector(outF1); std::cout << ", "; printVector(outB1);
        std::cout << ") and ("; printVector(outF2); std::cout << ", "; printVector(outB2); std::cout << ")\n";
        std::cout << "  Expected: ([], []) and ([99], [])\n";

        assert(outF1.empty() && outB1.empty());
        assert(outF2 == inputOne && outB2.empty());
        freeList(f1);
        freeList(b1);
        freeList(f2);
        freeList(b2);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
