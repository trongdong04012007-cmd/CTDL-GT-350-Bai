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

// Tron hai danh sach lien ket da sap xep tang dan
Node* sortedMerge(Node* a, Node* b) {
    Node dummy(0);
    Node* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (a->data <= b->data) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
}

// Tach danh sach thanh hai nua (front va back)
void splitList(Node* source, Node*& frontRef, Node*& backRef) {
    if (source == nullptr || source->next == nullptr) {
        frontRef = source;
        backRef = nullptr;
        return;
    }
    Node* slow = source;
    Node* fast = source->next;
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

// Sap xep danh sach lien ket bang Merge Sort (O(N log N))
void mergeSort(Node*& headRef) {
    Node* head = headRef;
    if (head == nullptr || head->next == nullptr) {
        return;
    }
    Node* a = nullptr;
    Node* b = nullptr;

    splitList(head, a, b);
    mergeSort(a);
    mergeSort(b);

    headRef = sortedMerge(a, b);
}

int main() {
    // Test 1: Danh sach ngau nhien chua sap xep
    {
        std::vector<int> input = {5, 3, 4, 1, 2};
        Node* head = buildList(input);
        mergeSort(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {1, 2, 3, 4, 5};

        std::cout << "Test 1:\n";
        std::cout << "  Input   : "; printVector(input); std::cout << "\n";
        std::cout << "  Output  : "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";

        assert(output == expected);
        freeList(head);
    }

    // Test 2: Danh sach rong va danh sach 1 phan tu
    {
        std::vector<int> inputEmpty;
        Node* headEmpty = buildList(inputEmpty);
        mergeSort(headEmpty);
        std::vector<int> outputEmpty = toVector(headEmpty);

        std::vector<int> inputSingle = {42};
        Node* headSingle = buildList(inputSingle);
        mergeSort(headSingle);
        std::vector<int> outputSingle = toVector(headSingle);

        std::cout << "Test 2:\n";
        std::cout << "  Input   : "; printVector(inputEmpty); std::cout << " and "; printVector(inputSingle); std::cout << "\n";
        std::cout << "  Output  : "; printVector(outputEmpty); std::cout << " and "; printVector(outputSingle); std::cout << "\n";
        std::cout << "  Expected: [] and [42]\n";

        assert(outputEmpty.empty());
        assert(outputSingle == inputSingle);
        freeList(headEmpty);
        freeList(headSingle);
    }

    // Test 3: Danh sach giam dan, co so am va gia tri trung lap
    {
        std::vector<int> input = {6, 3, 4, 8, 2, 9, 3, -4, 0, -4};
        Node* head = buildList(input);
        mergeSort(head);
        std::vector<int> output = toVector(head);
        std::vector<int> expected = {-4, -4, 0, 2, 3, 3, 4, 6, 8, 9};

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
