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

// Chen mot nut moi vao dau danh sach (O(1))
void pushFront(Node*& head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;
}

// Chen mot nut moi vao cuoi danh sach (O(n))
void pushBack(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = newNode;
}

// Chen mot nut moi sau mot nut cho truoc
bool insertAfter(Node* prevNode, int val) {
    if (prevNode == nullptr) {
        return false;
    }
    Node* newNode = new Node(val);
    newNode->next = prevNode->next;
    prevNode->next = newNode;
    return true;
}

// Xay dung danh sach lien ket tu mang cho truoc (giu nguyen thu tu)
Node* constructList(const std::vector<int>& keys) {
    Node* head = nullptr;
    Node* tail = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        Node* newNode = new Node(keys[i]);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    return head;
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
    // Test 1: Xay dung danh sach tu mang va chen dau, chen cuoi, chen giua
    {
        int arr[] = {2, 4, 6};
        std::vector<int> keys(arr, arr + 3);
        Node* head = constructList(keys);

        pushFront(head, 1);         // [1, 2, 4, 6]
        pushBack(head, 8);          // [1, 2, 4, 6, 8]
        insertAfter(head->next, 3); // chen 3 sau nut thu hai (2) -> [1, 2, 3, 4, 6, 8]

        std::vector<int> output = toVector(head);
        int expArr[] = {1, 2, 3, 4, 6, 8};
        std::vector<int> expected(expArr, expArr + 6);

        std::cout << "Test 1 | Input: [2, 4, 6] + pushFront(1) + pushBack(8) + insertAfter(2, 3) | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
        freeList(head);
    }

    // Test 2: Danh sach rong -> chen vao cuoi va dau
    {
        std::vector<int> emptyKeys;
        Node* head = constructList(emptyKeys);
        assert(head == nullptr);

        pushBack(head, 100);
        pushFront(head, 50);

        std::vector<int> output = toVector(head);
        int expArr[] = {50, 100};
        std::vector<int> expected(expArr, expArr + 2);

        std::cout << "Test 2 | Input: [] + pushBack(100) + pushFront(50) | Output: "
                  << vecToStr(output) << " | Expected: " << vecToStr(expected) << "\n";
        assert(output == expected);
        freeList(head);
    }

    // Test 3: Chen sau con tro nullptr va danh sach co gia tri am/trung lap
    {
        int arr[] = {-5, -5, 0};
        std::vector<int> keys(arr, arr + 3);
        Node* head = constructList(keys);

        bool invalidInsert = insertAfter(nullptr, 99);
        assert(!invalidInsert);
        pushBack(head, -5);

        std::vector<int> output = toVector(head);
        int expArr[] = {-5, -5, 0, -5};
        std::vector<int> expected(expArr, expArr + 4);

        std::cout << "Test 3 | Input: [-5, -5, 0] + insertAfter(null, 99) + pushBack(-5) | Output: "
                  << vecToStr(output) << ", invalidInsert=" << invalidInsert
                  << " | Expected: " << vecToStr(expected) << ", invalidInsert=0\n";
        assert(output == expected);
        freeList(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
