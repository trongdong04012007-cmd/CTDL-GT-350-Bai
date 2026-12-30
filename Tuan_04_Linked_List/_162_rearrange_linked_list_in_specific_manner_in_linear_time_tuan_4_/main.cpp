#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

Node* createList(const std::vector<int>& vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (std::size_t i = 0; i < vals.size(); ++i) {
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

// Sap xep lai danh sach trong thoi gian tuyen tinh O(n):
// Giu cac node vi tri le (1, 3, 5, ...) theo thu tu xuoi,
// va chuyen cac node vi tri chan (2, 4, 6, ...) ve cuoi theo thu tu nguoc lai.
Node* rearrangeLinear(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    Node* odd = head;       // Con tro duyet cac node vi tri le
    Node* even = nullptr;   // Dau danh sach cac node vi tri chan (chen dau de dao nguoc)

    while (odd != nullptr && odd->next != nullptr) {
        // Tach node vi tri chan ngay sau odd
        Node* evenNode = odd->next;
        odd->next = evenNode->next;

        // Chen node chan vao dau danh sach even (tao thu tu nguoc)
        evenNode->next = even;
        even = evenNode;

        // Neu van con node le tiep theo thi di tiep, nguoc lai dung tai node le cuoi
        if (odd->next == nullptr) {
            break;
        }
        odd = odd->next;
    }

    // Noi danh sach even (da dao nguoc) vao sau node le cuoi cung
    odd->next = even;
    return head;
}

void runTest(int testId,
             const std::vector<int>& vals,
             const std::vector<int>& expected) {
    Node* head = createList(vals);
    head = rearrangeLinear(head);
    std::vector<int> actual = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(vals);
    std::cout << "\n  Output  : ";
    printVector(actual);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(actual == expected);
    freeList(head);
}

int main() {
    // Test 1: So luong phan tu chan
    runTest(1, {1, 2, 3, 4, 5, 6}, {1, 3, 5, 6, 4, 2});

    // Test 2: So luong phan tu le
    runTest(2, {1, 2, 3, 4, 5, 6, 7}, {1, 3, 5, 7, 6, 4, 2});

    // Test 3: Truong hop bien (rong, 1 phan tu, 2 phan tu)
    runTest(3, {}, {});
    runTest(4, {42}, {42});
    runTest(5, {10, 20}, {10, 20});

    std::cout << "All tests passed!\n";
    return 0;
}
