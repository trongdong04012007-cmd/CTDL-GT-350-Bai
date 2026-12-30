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

// Chen xen ke cac nut cua danh sach b vao cac vi tri xen ke trong danh sach a (in-place).
// Phan du cua b (neu b dai hon a) duoc giu lai trong b.
void mergeAlternateIntoFirst(Node* a, Node*& b) {
    Node* aCurr = a;
    Node* bCurr = b;

    while (aCurr != nullptr && bCurr != nullptr) {
        Node* aNext = aCurr->next;
        Node* bNext = bCurr->next;

        // Chen bCurr vao ngay sau aCurr va noi tiep toi aNext
        bCurr->next = aNext;
        aCurr->next = bCurr;

        // Tien sang cap nut tiep theo
        aCurr = aNext;
        bCurr = bNext;
    }

    // Cap nhat dau danh sach thu hai thanh phan du con lai
    b = bCurr;
}

void runTest(int testId, const std::vector<int>& v1, const std::vector<int>& v2,
             const std::vector<int>& expA, const std::vector<int>& expB) {
    Node* a = buildList(v1);
    Node* b = buildList(v2);

    mergeAlternateIntoFirst(a, b);
    std::vector<int> outA = toVector(a);
    std::vector<int> outB = toVector(b);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: A = ";
    printVector(v1);
    std::cout << ", B = ";
    printVector(v2);
    std::cout << "\nOutput: A = ";
    printVector(outA);
    std::cout << ", B = ";
    printVector(outB);
    std::cout << "\nExpected: A = ";
    printVector(expA);
    std::cout << ", B = ";
    printVector(expB);
    std::cout << "\n\n";

    assert(outA == expA);
    assert(outB == expB);

    freeList(a);
    freeList(b);
}

int main() {
    // Test 1: Danh sach B dai hon danh sach A -> phan du giu lai trong B
    runTest(1, {1, 2, 3}, {4, 5, 6, 7, 8}, {1, 4, 2, 5, 3, 6}, {7, 8});

    // Test 2: Danh sach A dai hon danh sach B -> B tro thanh rong
    runTest(2, {-1, 0, 10, 10}, {5, 6}, {-1, 5, 0, 6, 10, 10}, {});

    // Test 3: Danh sach A rong -> A van rong, B giu nguyen
    runTest(3, {}, {7, 8, 9}, {}, {7, 8, 9});

    // Test 4: Danh sach B rong -> A giu nguyen, B rong
    runTest(4, {1, 2}, {}, {1, 2}, {});

    std::cout << "All tests passed!\n";
    return 0;
}
