#include <cassert>
#include <iostream>
#include <unordered_set>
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

// Chuyen danh sach lien ket ve vector de de kiem tra va in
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

// In vector dang [a, b, c]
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

// Loai bo cac node trung lap, giu lai lan xuat hien dau tien
Node* removeDuplicates(Node* head) {
    std::unordered_set<int> seen;
    Node* curr = head;
    Node* prev = nullptr;

    while (curr != nullptr) {
        if (seen.find(curr->data) != seen.end()) {
            // Node da ton tai trong tap seen -> go bo node hien tai
            prev->next = curr->next;
            delete curr;
            curr = prev->next;
        } else {
            // Lan dau gap gia tri nay -> luu vao seen va di tiep
            seen.insert(curr->data);
            prev = curr;
            curr = curr->next;
        }
    }
    return head;
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    Node* head = buildList(input);
    head = removeDuplicates(head);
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
    // Test 1: Truong hop co ban voi nhieu gia tri trung lap
    runTest(1, {5, 3, 4, 2, 5, 4, 1, 3}, {5, 3, 4, 2, 1});

    // Test 2: Tat ca phan tu giong nhau
    runTest(2, {7, 7, 7, 7}, {7});

    // Test 3: Danh sach rong va danh sach 1 phan tu
    runTest(3, {}, {});
    runTest(4, {42}, {42});

    // Test 4: So am, so 0 va khong co trung lap
    runTest(5, {-2, 0, -2, 5, 0, -8, 5}, {-2, 0, 5, -8});

    std::cout << "All tests passed!\n";
    return 0;
}
