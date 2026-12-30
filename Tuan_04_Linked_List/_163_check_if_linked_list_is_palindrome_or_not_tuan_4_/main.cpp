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

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr != nullptr) {
        Node* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

// Kiem tra danh sach lien ket doi xung (O(n) thoi gian, O(1) khong gian phu)
// Dong thoi khoi phuc lai cau truc ban dau cho nua sau sau khi kiem tra
bool isPalindrome(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return true;
    }

    // Buoc 1: Tim diem giua bang hai con tro nhanh - cham
    Node* slow = head;
    Node* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Buoc 2: Dao nguoc nua sau cua danh sach
    Node* secondHalf = reverseList(slow->next);

    // Buoc 3: So sanh nua dau va nua sau da dao nguoc
    Node* p1 = head;
    Node* p2 = secondHalf;
    bool result = true;
    while (p2 != nullptr) {
        if (p1->data != p2->data) {
            result = false;
            break;
        }
        p1 = p1->next;
        p2 = p2->next;
    }

    // Buoc 4: Khoi phuc lai nua sau ve trang thai ban dau
    slow->next = reverseList(secondHalf);

    return result;
}

void runTest(int testId, const std::vector<int>& vals, bool expected) {
    Node* head = createList(vals);
    bool actual = isPalindrome(head);
    std::vector<int> afterCheck = toVector(head);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(vals);
    std::cout << "\n  Output  : " << (actual ? "true" : "false") << "\n";
    std::cout << "  Expected: " << (expected ? "true" : "false") << "\n";

    assert(actual == expected);
    assert(afterCheck == vals); // Dam bao danh sach duoc khoi phuc nguyen ven
    freeList(head);
}

int main() {
    // Test 1: Palindrome do dai le
    runTest(1, {1, 2, 3, 2, 1}, true);

    // Test 2: Palindrome do dai chan
    runTest(2, {10, 20, 20, 10}, true);

    // Test 3: Khong phai palindrome
    runTest(3, {1, 2, 3, 4, 1}, false);

    // Test 4: Truong hop bien (rong, 1 phan tu, 2 phan tu khac nhau)
    runTest(4, {}, true);
    runTest(5, {7}, true);
    runTest(6, {-1, 1}, false);

    std::cout << "All tests passed!\n";
    return 0;
}
