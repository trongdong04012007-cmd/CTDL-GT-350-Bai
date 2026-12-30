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

// Sao chep sau (deep clone) mot danh sach lien ket don bang nut gia (O(n) thoi gian, O(1) bo nho phu)
Node* cloneList(const Node* head) {
    Node dummy(0);
    Node* tail = &dummy;
    const Node* curr = head;

    while (curr != nullptr) {
        tail->next = new Node(curr->data);
        tail = tail->next;
        curr = curr->next;
    }

    return dummy.next;
}

Node* buildList(const std::vector<int>& arr) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < arr.size(); ++i) {
        tail->next = new Node(arr[i]);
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

// Kiem tra tat ca cac nut trong ban sao deu co dia chi khac ban goc
bool hasDisjointNodes(const Node* a, const Node* b) {
    while (a != nullptr && b != nullptr) {
        if (a == b) {
            return false;
        }
        a = a->next;
        b = b->next;
    }
    return a == nullptr && b == nullptr;
}

void freeList(Node*& head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

std::string vecToStr(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Sao chep danh sach nhieu phan tu va kiem tra tinh doc lap
    {
        int arr[] = {1, 2, 3, 4, 5};
        std::vector<int> input(arr, arr + 5);
        Node* orig = buildList(input);
        Node* cloned = cloneList(orig);

        assert(hasDisjointNodes(orig, cloned));
        // Thay doi gia tri tren ban goc de chac chan ban sao khong bi anh huong
        orig->data = 999;
        std::vector<int> clonedVec = toVector(cloned);

        std::cout << "Test 1 | Input: [1, 2, 3, 4, 5] (mutate orig[0]=999) | Output clone: "
                  << vecToStr(clonedVec) << " | Expected: " << vecToStr(input) << "\n";
        assert(clonedVec == input);

        freeList(orig);
        freeList(cloned);
    }

    // Test 2: Sao chep danh sach rong
    {
        Node* orig = nullptr;
        Node* cloned = cloneList(orig);

        std::cout << "Test 2 | Input: nullptr | Output clone: "
                  << (cloned == nullptr ? "nullptr" : "non-null")
                  << " | Expected: nullptr\n";
        assert(cloned == nullptr);
    }

    // Test 3: Danh sach co 1 phan tu va danh sach co so am/trung lap
    {
        int arr[] = {-5, -5, 0, 10};
        std::vector<int> input(arr, arr + 4);
        Node* orig = buildList(input);
        Node* cloned = cloneList(orig);

        assert(hasDisjointNodes(orig, cloned));
        freeList(orig); // Giai phong ban goc truoc, ban sao van phai hoat dong binh thuong
        std::vector<int> clonedVec = toVector(cloned);

        std::cout << "Test 3 | Input: [-5, -5, 0, 10] (freed original) | Output clone: "
                  << vecToStr(clonedVec) << " | Expected: " << vecToStr(input) << "\n";
        assert(clonedVec == input);

        freeList(cloned);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
