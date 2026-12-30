#include <cassert>
#include <iostream>
#include <utility>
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

// Chuyen danh sach lien ket ve vector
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

// Kiem tra tinh chat xen ke: a[0] <= a[1] >= a[2] <= a[3] >= ...
bool isAlternatingLowHigh(const std::vector<int>& v) {
    for (size_t i = 1; i < v.size(); i += 2) {
        if (v[i] < v[i - 1]) {
            return false;
        }
        if (i + 1 < v.size() && v[i] < v[i + 1]) {
            return false;
        }
    }
    return true;
}

// Sap xep lai danh sach theo dang thung lung - dinh (low, high, low, high, ...)
Node* rearrangeAlternating(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head;
    }

    Node* prev = head;
    Node* curr = head->next;

    while (curr != nullptr) {
        // Dam bao nut tai vi tri le (curr) >= nut truoc do (prev)
        if (prev->data > curr->data) {
            std::swap(prev->data, curr->data);
        }

        // Dam bao nut tai vi tri le (curr) >= nut ke tiep (curr->next)
        if (curr->next != nullptr && curr->next->data > curr->data) {
            std::swap(curr->next->data, curr->data);
        }

        // Nhay sang cap (low, high) tiep theo
        prev = curr->next;
        if (prev == nullptr) {
            break;
        }
        curr = prev->next;
    }

    return head;
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    Node* head = buildList(input);
    head = rearrangeAlternating(head);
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
    assert(isAlternatingLowHigh(output));
    freeList(head);
}

int main() {
    // Test 1: Day tang dan
    runTest(1, {1, 2, 3, 4, 5, 6, 7}, {1, 3, 2, 5, 4, 7, 6});

    // Test 2: Day hon hop co dinh va thung lung san
    runTest(2, {9, 6, 8, 3, 7}, {6, 9, 3, 8, 7});

    // Test 3: Truong hop bien (rong, 1 phan tu, 2 phan tu giam dan)
    runTest(3, {}, {});
    runTest(4, {10}, {10});
    runTest(5, {5, -3}, {-3, 5});

    // Test 4: Co gia tri am va trung lap
    runTest(6, {-1, -5, 0, -5, 4, 2}, {-5, 0, -5, 4, -1, 2});

    std::cout << "All tests passed!\n";
    return 0;
}
