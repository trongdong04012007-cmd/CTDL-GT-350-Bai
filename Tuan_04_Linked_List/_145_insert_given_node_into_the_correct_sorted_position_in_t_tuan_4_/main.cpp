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

// Chen newNode vao dung vi tri tang dan trong danh sach da sap xep
void sortedInsert(Node*& head, Node* newNode) {
    if (newNode == nullptr) {
        return;
    }
    Node dummy(0);
    dummy.next = head;
    Node* curr = &dummy;

    // Tim node dung ngay truoc vi tri can chen
    while (curr->next != nullptr && curr->next->data < newNode->data) {
        curr = curr->next;
    }

    newNode->next = curr->next;
    curr->next = newNode;
    head = dummy.next;
}

int main() {
    // Test 1: Chen vao giua danh sach tang dan
    {
        std::vector<int> input = {1, 3, 5, 7};
        int val = 4;
        Node* head = buildList(input);
        sortedInsert(head, new Node(val));
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {1, 3, 4, 5, 7};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : list="; printVector(input); std::cout << ", newNode=" << val << "\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 2: Chen vao danh sach rong
    {
        std::vector<int> input;
        int val = 10;
        Node* head = buildList(input);
        sortedInsert(head, new Node(val));
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {10};

        std::cout << "Test 2:\n";
        std::cout << "  Input   : list="; printVector(input); std::cout << ", newNode=" << val << "\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 3: Chen vao dau, cuoi va gia tri trung lap / am
    {
        std::vector<int> input = {-5, 0, 5, 5};
        Node* head = buildList(input);
        sortedInsert(head, new Node(-10));
        sortedInsert(head, new Node(5));
        sortedInsert(head, new Node(20));
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {-10, -5, 0, 5, 5, 5, 20};

        std::cout << "Test 3:\n";
        std::cout << "  Input   : list="; printVector(input); std::cout << ", insert -10, 5, 20\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
