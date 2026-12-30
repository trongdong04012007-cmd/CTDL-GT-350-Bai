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

// Tao danh sach lien ket don tu vector
Node* buildList(const std::vector<int>& arr) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < arr.size(); ++i) {
        tail->next = new Node(arr[i]);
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

void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// Tach danh sach thanh 2 nua bang con tro nhanh - cham (slow/fast pointers)
void splitList(Node* source, Node*& frontRef, Node*& backRef) {
    if (source == nullptr || source->next == nullptr) {
        frontRef = source;
        backRef = nullptr;
        return;
    }

    Node* slow = source;
    Node* fast = source->next;

    // fast di 2 buoc, slow di 1 buoc de slow dung ngay truoc diem giua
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

// Tron 2 danh sach da sap xep tang dan (dung nut gia de khong ton bo nho stack)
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

// Thuat toan Merge Sort cho danh sach lien ket don
void mergeSort(Node*& headRef) {
    if (headRef == nullptr || headRef->next == nullptr) {
        return;
    }

    Node* a = nullptr;
    Node* b = nullptr;

    splitList(headRef, a, b);
    mergeSort(a);
    mergeSort(b);

    headRef = sortedMerge(a, b);
}

int main() {
    struct TestCase {
        std::vector<int> input;
        std::vector<int> expected;
    };

    std::vector<TestCase> tests;
    {
        TestCase t;
        int a[] = {4, 2, 1, 3, 5};
        int e[] = {1, 2, 3, 4, 5};
        t.input.assign(a, a + 5);
        t.expected.assign(e, e + 5);
        tests.push_back(t);
    }
    {
        TestCase t;
        tests.push_back(t); // empty list
    }
    {
        TestCase t;
        t.input.push_back(42);
        t.expected.push_back(42);
        tests.push_back(t);
    }
    {
        TestCase t;
        int a[] = {3, -1, 0, -1, 5, 3, -10};
        int e[] = {-10, -1, -1, 0, 3, 3, 5};
        t.input.assign(a, a + 7);
        t.expected.assign(e, e + 7);
        tests.push_back(t);
    }
    {
        TestCase t;
        int a[] = {5, 4, 3, 2, 1};
        int e[] = {1, 2, 3, 4, 5};
        t.input.assign(a, a + 5);
        t.expected.assign(e, e + 5);
        tests.push_back(t);
    }

    for (size_t i = 0; i < tests.size(); ++i) {
        Node* head = buildList(tests[i].input);
        mergeSort(head);
        std::vector<int> output = toVector(head);

        std::cout << "Test " << (i + 1)
                  << " | Input: " << vecToStr(tests[i].input)
                  << " | Output: " << vecToStr(output)
                  << " | Expected: " << vecToStr(tests[i].expected) << "\n";

        assert(output == tests[i].expected);
        freeList(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
