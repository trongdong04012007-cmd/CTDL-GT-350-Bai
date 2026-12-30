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

// Di chuyen node dau cua danh sach source sang dau danh sach dest
bool moveNode(Node*& destRef, Node*& sourceRef) {
    if (sourceRef == nullptr) {
        return false;
    }
    Node* nodeToMove = sourceRef;
    sourceRef = sourceRef->next;
    nodeToMove->next = destRef;
    destRef = nodeToMove;
    return true;
}

int main() {
    // Test 1: Ca hai danh sach deu co phan tu
    {
        std::vector<int> inA = {1, 2, 3};
        std::vector<int> inB = {6, 4, 2};
        Node* a = buildList(inA);
        Node* b = buildList(inB);

        bool moved = moveNode(a, b);
        std::vector<int> outA = toVector(a);
        std::vector<int> outB = toVector(b);
        std::vector<int> expA = {6, 1, 2, 3};
        std::vector<int> expB = {4, 2};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : dest=" << formatVector(inA) << ", source=" << formatVector(inB) << "\n";
        std::cout << "  Output  : dest=" << formatVector(outA) << ", source=" << formatVector(outB) << "\n";
        std::cout << "  Expected: dest=" << formatVector(expA) << ", source=" << formatVector(expB) << "\n";

        assert(moved);
        assert(outA == expA);
        assert(outB == expB);
        freeList(a);
        freeList(b);
    }

    // Test 2: Danh sach dich rong, danh sach nguon co 1 phan tu
    {
        std::vector<int> inA;
        std::vector<int> inB = {99};
        Node* a = buildList(inA);
        Node* b = buildList(inB);

        bool moved = moveNode(a, b);
        std::vector<int> outA = toVector(a);
        std::vector<int> outB = toVector(b);
        std::vector<int> expA = {99};
        std::vector<int> expB;

        std::cout << "Test 2:\n";
        std::cout << "  Input   : dest=" << formatVector(inA) << ", source=" << formatVector(inB) << "\n";
        std::cout << "  Output  : dest=" << formatVector(outA) << ", source=" << formatVector(outB) << "\n";
        std::cout << "  Expected: dest=" << formatVector(expA) << ", source=" << formatVector(expB) << "\n";

        assert(moved);
        assert(outA == expA);
        assert(outB == expB);
        freeList(a);
        freeList(b);
    }

    // Test 3: Danh sach nguon rong (khong co gi de di chuyen)
    {
        std::vector<int> inA = {10, 20};
        std::vector<int> inB;
        Node* a = buildList(inA);
        Node* b = buildList(inB);

        bool moved = moveNode(a, b);
        std::vector<int> outA = toVector(a);
        std::vector<int> outB = toVector(b);

        std::cout << "Test 3:\n";
        std::cout << "  Input   : dest=" << formatVector(inA) << ", source=" << formatVector(inB) << "\n";
        std::cout << "  Output  : moved=" << (moved ? "true" : "false")
                  << ", dest=" << formatVector(outA) << ", source=" << formatVector(outB) << "\n";
        std::cout << "  Expected: moved=false, dest=" << formatVector(inA) << ", source=[]\n";

        assert(!moved);
        assert(outA == inA);
        assert(outB.empty());
        freeList(a);
        freeList(b);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
