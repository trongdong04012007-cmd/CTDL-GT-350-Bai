#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Tao danh sach lien ket tu vector
Node* createList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (std::size_t i = 0; i < vals.size(); ++i) {
        tail->next = new Node(vals[i]);
        tail = tail->next;
    }
    return dummy.next;
}

// Chuyen danh sach lien ket thanh vector de kiem tra
std::vector<int> toVector(const Node* head) {
    std::vector<int> res;
    while (head != nullptr) {
        res.push_back(head->data);
        head = head->next;
    }
    return res;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// Tron hai danh sach lien ket da sap xep tang dan thanh mot danh sach giam dan
// Bang cach chon phan tu nho hon o dau moi danh sach va chen vao dau ket qua
Node* mergeReverse(Node* a, Node* b) {
    Node* result = nullptr;

    while (a != nullptr && b != nullptr) {
        if (a->data <= b->data) {
            Node* nextA = a->next;
            a->next = result;
            result = a;
            a = nextA;
        } else {
            Node* nextB = b->next;
            b->next = result;
            result = b;
            b = nextB;
        }
    }

    // Chen cac phan tu con lai cua danh sach a (neu co) vao dau ket qua
    while (a != nullptr) {
        Node* nextA = a->next;
        a->next = result;
        result = a;
        a = nextA;
    }

    // Chen cac phan tu con lai cua danh sach b (neu co) vao dau ket qua
    while (b != nullptr) {
        Node* nextB = b->next;
        b->next = result;
        result = b;
        b = nextB;
    }

    return result;
}

void runTest(int testId,
             const std::vector<int>& listA,
             const std::vector<int>& listB,
             const std::vector<int>& expected) {
    Node* a = createList(listA);
    Node* b = createList(listB);
    Node* merged = mergeReverse(a, b);
    std::vector<int> actual = toVector(merged);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : A = ";
    printVector(listA);
    std::cout << ", B = ";
    printVector(listB);
    std::cout << "\n  Output  : ";
    printVector(actual);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(actual == expected);
    freeList(merged);
}

int main() {
    // Test 1: Truong hop co ban
    runTest(1, {1, 3, 5}, {2, 6, 7, 10}, {10, 7, 6, 5, 3, 2, 1});

    // Test 2: Mot danh sach rong
    runTest(2, {}, {1, 4, 9}, {9, 4, 1});

    // Test 3: Ca hai danh sach rong
    runTest(3, {}, {}, {});

    // Test 4: Chua so am va phan tu trung lap
    runTest(4, {-5, -1, 2, 2}, {-3, 2, 8}, {8, 2, 2, 2, -1, -3, -5});

    std::cout << "All tests passed!\n";
    return 0;
}
