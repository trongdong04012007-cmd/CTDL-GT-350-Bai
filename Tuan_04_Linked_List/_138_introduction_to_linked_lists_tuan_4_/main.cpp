#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Dinh nghia cau truc mot nut trong danh sach lien ket don
struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Duyet danh sach va tra ve mang gia tri cac nut theo thu tu
std::vector<int> traverseList(const Node* head) {
    std::vector<int> result;
    const Node* current = head;
    while (current != nullptr) {
        result.push_back(current->data);
        current = current->next;
    }
    return result;
}

// Tinh do dai danh sach lien ket
int getLength(const Node* head) {
    int count = 0;
    const Node* current = head;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

// Tim kiem gia tri trong danh sach lien ket
bool searchValue(const Node* head, int target) {
    const Node* current = head;
    while (current != nullptr) {
        if (current->data == target) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// Giai phong bo nho toan bo danh sach
void freeList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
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
    // Test 1: Khoi tao danh sach lien ket 3 nut: 10 -> 20 -> 30 -> nullptr
    {
        Node* head = new Node(10);
        Node* second = new Node(20);
        Node* third = new Node(30);

        head->next = second;
        second->next = third;

        std::vector<int> traversal = traverseList(head);
        int len = getLength(head);
        bool found20 = searchValue(head, 20);
        bool found99 = searchValue(head, 99);

        std::vector<int> expected;
        expected.push_back(10);
        expected.push_back(20);
        expected.push_back(30);

        std::cout << "Test 1 | Input: 10->20->30 | Output: " << vecToStr(traversal)
                  << ", len=" << len << ", has20=" << found20 << ", has99=" << found99
                  << " | Expected: " << vecToStr(expected) << ", len=3, has20=1, has99=0\n";

        assert(traversal == expected);
        assert(len == 3);
        assert(found20 == true);
        assert(found99 == false);

        freeList(head);
        assert(head == nullptr);
    }

    // Test 2: Danh sach chi co 1 nut (truong hop bien)
    {
        Node* head = new Node(-7);
        std::vector<int> traversal = traverseList(head);
        int len = getLength(head);
        bool foundNeg7 = searchValue(head, -7);

        std::vector<int> expected;
        expected.push_back(-7);

        std::cout << "Test 2 | Input: -7->nullptr | Output: " << vecToStr(traversal)
                  << ", len=" << len << ", hasNeg7=" << foundNeg7
                  << " | Expected: [-7], len=1, hasNeg7=1\n";

        assert(traversal == expected);
        assert(len == 1);
        assert(foundNeg7 == true);

        freeList(head);
        assert(head == nullptr);
    }

    // Test 3: Danh sach rong (nullptr)
    {
        Node* head = nullptr;
        std::vector<int> traversal = traverseList(head);
        int len = getLength(head);
        bool found10 = searchValue(head, 10);

        std::vector<int> expected;
        std::cout << "Test 3 | Input: nullptr | Output: " << vecToStr(traversal)
                  << ", len=" << len << ", has10=" << found10
                  << " | Expected: [], len=0, has10=0\n";

        assert(traversal == expected);
        assert(len == 0);
        assert(found10 == false);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
