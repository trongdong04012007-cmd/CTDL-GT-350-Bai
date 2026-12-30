#include <cassert>
#include <iostream>
#include <vector>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

Node* buildList(const std::vector<int>& arr) {
    Node dummy(0);
    Node* tail = &dummy;
    for (size_t i = 0; i < arr.size(); ++i) {
        tail->next = new Node(arr[i]);
        tail = tail->next;
    }
    return dummy.next;
}

// Xoa toan bo danh sach lien ket don va dat head = nullptr de tranh con tro treo (dangling pointer)
// Tra ve so luong nut da giai phong de kiem chung
int deleteList(Node*& head) {
    int deletedCount = 0;
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
        ++deletedCount;
    }
    head = nullptr;
    return deletedCount;
}

int main() {
    // Test 1: Xoa danh sach co nhieu phan tu
    {
        int arr[] = {10, 20, 30, 40};
        std::vector<int> input(arr, arr + 4);
        Node* head = buildList(input);

        int deleted = deleteList(head);
        std::cout << "Test 1 | Input: [10, 20, 30, 40] | Output: deleted=" << deleted
                  << ", headIsNull=" << (head == nullptr)
                  << " | Expected: deleted=4, headIsNull=1\n";
        assert(deleted == 4);
        assert(head == nullptr);
    }

    // Test 2: Xoa danh sach chi co 1 phan tu
    {
        Node* head = new Node(5);
        int deleted = deleteList(head);
        std::cout << "Test 2 | Input: [5] | Output: deleted=" << deleted
                  << ", headIsNull=" << (head == nullptr)
                  << " | Expected: deleted=1, headIsNull=1\n";
        assert(deleted == 1);
        assert(head == nullptr);
    }

    // Test 3: Xoa danh sach dang rong (truong hop bien)
    {
        Node* head = nullptr;
        int deleted = deleteList(head);
        std::cout << "Test 3 | Input: nullptr | Output: deleted=" << deleted
                  << ", headIsNull=" << (head == nullptr)
                  << " | Expected: deleted=0, headIsNull=1\n";
        assert(deleted == 0);
        assert(head == nullptr);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
