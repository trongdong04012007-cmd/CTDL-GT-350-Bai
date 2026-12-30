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

// Loai bo cac node trung lap trong danh sach lien ket da sap xep
void removeDuplicates(Node* head) {
    Node* curr = head;
    while (curr != nullptr && curr->next != nullptr) {
        if (curr->data == curr->next->data) {
            Node* dup = curr->next;
            curr->next = dup->next;
            delete dup;
        } else {
            curr = curr->next;
        }
    }
}

int main() {
    // Test 1: Danh sach co nhieu nhom phan tu trung lap
    {
        std::vector<int> input = {1, 2, 2, 2, 3, 4, 4, 5};
        Node* head = buildList(input);
        removeDuplicates(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {1, 2, 3, 4, 5};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 2: Danh sach rong va danh sach tat ca phan tu giong nhau
    {
        std::vector<int> inputEmpty;
        Node* headEmpty = buildList(inputEmpty);
        removeDuplicates(headEmpty);
        std::vector<int> outEmpty = toVector(headEmpty);

        std::vector<int> inputAllSame = {7, 7, 7, 7};
        Node* headSame = buildList(inputAllSame);
        removeDuplicates(headSame);
        std::vector<int> outSame = toVector(headSame);
        std::vector<int> expSame = {7};

        std::cout << "Test 2:\n";
        std::cout << "  Input   : "; printVector(inputEmpty); std::cout << " and "; printVector(inputAllSame); std::cout << "\n";
        std::cout << "  Output  : "; printVector(outEmpty); std::cout << " and "; printVector(outSame); std::cout << "\n";
        std::cout << "  Expected: [] and [7]\n";

        assert(outEmpty.empty());
        assert(outSame == expSame);
        freeList(headEmpty);
        freeList(headSame);
    }

    // Test 3: Danh sach co so am trung lap va khong co trung lap
    {
        std::vector<int> input = {-10, -10, -3, 0, 0, 8};
        Node* head = buildList(input);
        removeDuplicates(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {-10, -3, 0, 8};

        std::cout << "Test 3:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
