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

// Giu lai m node, sau do xoa n node ke tiep, lap lai den het danh sach
Node* deleteNodes(Node* head, int m, int n) {
    if (head == nullptr || n <= 0) {
        return head;
    }

    // Neu m <= 0, khong giu node nao va xoa toan bo danh sach
    if (m <= 0) {
        freeList(head);
        return nullptr;
    }

    Node* curr = head;
    while (curr != nullptr) {
        // Bo qua m node (da dung tai node thu 1 nen di them m - 1 buoc)
        for (int count = 1; count < m && curr != nullptr; ++count) {
            curr = curr->next;
        }
        if (curr == nullptr) {
            break;
        }

        // Xoa toi da n node tiep theo sau curr
        Node* del = curr->next;
        for (int count = 0; count < n && del != nullptr; ++count) {
            Node* temp = del;
            del = del->next;
            delete temp;
        }

        // Noi curr voi phan con lai sau khi xoa
        curr->next = del;
        curr = del;
    }

    return head;
}

void runTest(int testId,
             const std::vector<int>& vals,
             int m,
             int n,
             const std::vector<int>& expected) {
    Node* head = createList(vals);
    head = deleteNodes(head, m, n);
    std::vector<int> actual = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : list = ";
    printVector(vals);
    std::cout << ", M = " << m << ", N = " << n << "\n";
    std::cout << "  Output  : ";
    printVector(actual);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(actual == expected);
    freeList(head);
}

int main() {
    // Test 1: Truong hop co ban M = 2, N = 2
    runTest(1, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 2, 2, {1, 2, 5, 6, 9, 10});

    // Test 2: Danh sach ngan hon M va doan cuoi khong du N node
    runTest(2, {1, 2, 3, 4, 5}, 3, 4, {1, 2, 3});

    // Test 3: Truong hop bien M = 0 (xoa tat ca)
    runTest(3, {10, 20, 30}, 0, 2, {});

    // Test 4: Truong hop bien N = 0 (khong xoa node nao) va danh sach rong
    runTest(4, {5, 6, 7}, 2, 0, {5, 6, 7});
    runTest(5, {}, 2, 3, {});

    std::cout << "All tests passed!\n";
    return 0;
}
