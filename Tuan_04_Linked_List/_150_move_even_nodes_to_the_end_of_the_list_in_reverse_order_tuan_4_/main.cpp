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

// Chuyen cac node o vi tri chan (1-based: 2, 4, 6, ...) ve cuoi danh sach theo thu tu dao nguoc
void rearrangeEvenNodes(Node* head) {
    if (head == nullptr) {
        return;
    }

    Node* odd = head;
    Node* even = nullptr; // Danh sach chua cac node chan theo thu tu dao nguoc

    while (odd != nullptr && odd->next != nullptr) {
        Node* evenNode = odd->next;
        // Bo qua evenNode trong chuoi cac node le
        odd->next = evenNode->next;

        // Chen evenNode vao dau danh sach even de dao nguoc thu tu
        evenNode->next = even;
        even = evenNode;

        // Neu van con node le tiep theo thi tien len, nguoc lai giu odd o cuoi danh sach le
        if (odd->next != nullptr) {
            odd = odd->next;
        } else {
            break;
        }
    }

    // Noi danh sach chan (da dao nguoc) vao sau node le cuoi cung
    odd->next = even;
}

int main() {
    // Test 1: Danh sach do dai le (7 phan tu)
    {
        std::vector<int> input = {1, 2, 3, 4, 5, 6, 7};
        Node* head = buildList(input);
        rearrangeEvenNodes(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {1, 3, 5, 7, 6, 4, 2};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : " << formatVector(input) << "\n";
        std::cout << "  Output  : " << formatVector(output) << "\n";
        std::cout << "  Expected: " << formatVector(expected) << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 2: Danh sach do dai chan (6 phan tu voi gia tri tong quat)
    {
        std::vector<int> input = {10, 25, 30, 45, 50, 65};
        Node* head = buildList(input);
        rearrangeEvenNodes(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {10, 30, 50, 65, 45, 25};

        std::cout << "Test 2:\n";
        std::cout << "  Input   : " << formatVector(input) << "\n";
        std::cout << "  Output  : " << formatVector(output) << "\n";
        std::cout << "  Expected: " << formatVector(expected) << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 3: Truong hop bien (rong, 1 phan tu, 2 phan tu)
    {
        std::vector<int> inEmpty;
        Node* hEmpty = buildList(inEmpty);
        rearrangeEvenNodes(hEmpty);
        std::vector<int> outEmpty = toVector(hEmpty);

        std::vector<int> inOne = {5};
        Node* hOne = buildList(inOne);
        rearrangeEvenNodes(hOne);
        std::vector<int> outOne = toVector(hOne);

        std::vector<int> inTwo = {5, 8};
        Node* hTwo = buildList(inTwo);
        rearrangeEvenNodes(hTwo);
        std::vector<int> outTwo = toVector(hTwo);

        std::cout << "Test 3:\n";
        std::cout << "  Input   : [], [5], [5 -> 8]\n";
        std::cout << "  Output  : " << formatVector(outEmpty) << ", "
                  << formatVector(outOne) << ", " << formatVector(outTwo) << "\n";
        std::cout << "  Expected: [], [5], [5 -> 8]\n";

        assert(outEmpty.empty());
        assert(outOne == inOne);
        assert(outTwo == inTwo);
        freeList(hEmpty);
        freeList(hOne);
        freeList(hTwo);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
