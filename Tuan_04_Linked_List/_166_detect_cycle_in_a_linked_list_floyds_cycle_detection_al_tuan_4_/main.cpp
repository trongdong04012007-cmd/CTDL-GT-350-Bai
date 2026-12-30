#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

// Tao danh sach lien ket va tuy chon tao chu trinh tai vi tri cyclePos (-1 neu khong co)
Node* createListWithCycle(const std::vector<int>& vals, int cyclePos, Node** tailOut = nullptr) {
    if (vals.empty()) {
        if (tailOut != nullptr) *tailOut = nullptr;
        return nullptr;
    }

    Node dummy(0);
    Node* tail = &dummy;
    Node* cycleTarget = nullptr;

    for (std::size_t i = 0; i < vals.size(); ++i) {
        tail->next = new Node(vals[i]);
        tail = tail->next;
        if (static_cast<int>(i) == cyclePos) {
            cycleTarget = tail;
        }
    }

    if (tailOut != nullptr) {
        *tailOut = tail;
    }
    if (cycleTarget != nullptr) {
        tail->next = cycleTarget;
    }
    return dummy.next;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void freeListSafe(Node* head, Node* tail) {
    if (tail != nullptr) {
        tail->next = nullptr; // Cat chu trinh truoc khi giai phong bo nho
    }
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// Thuat toan Floyd's Cycle Detection (Tho va Rua)
// Tra ve true neu danh sach co chu trinh, nguoc lai tra ve false
bool detectCycle(const Node* head) {
    const Node* slow = head;
    const Node* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

// Mo rong: Tim node bat dau chu trinh (tra ve nullptr neu khong co chu trinh)
Node* detectCycleStart(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            // Dat lai slow ve head, cung tien 1 buoc moi lan de gap nhau tai cua chu trinh
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;
}

void runTest(int testId,
             const std::vector<int>& vals,
             int cyclePos,
             bool expectedHasCycle,
             int expectedStartVal) {
    Node* tail = nullptr;
    Node* head = createListWithCycle(vals, cyclePos, &tail);

    bool actualHasCycle = detectCycle(head);
    Node* startNode = detectCycleStart(head);
    int actualStartVal = (startNode != nullptr) ? startNode->data : -1;

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : list = ";
    printVector(vals);
    std::cout << ", cyclePos = " << cyclePos << "\n";
    std::cout << "  Output  : hasCycle = " << (actualHasCycle ? "true" : "false");
    if (actualHasCycle) {
        std::cout << ", startNode = " << actualStartVal;
    }
    std::cout << "\n  Expected: hasCycle = " << (expectedHasCycle ? "true" : "false");
    if (expectedHasCycle) {
        std::cout << ", startNode = " << expectedStartVal;
    }
    std::cout << "\n";

    assert(actualHasCycle == expectedHasCycle);
    if (expectedHasCycle) {
        assert(startNode != nullptr && actualStartVal == expectedStartVal);
    } else {
        assert(startNode == nullptr);
    }

    freeListSafe(head, tail);
}

int main() {
    // Test 1: Co chu trinh noi ve node giua (index 2, gia tri 3)
    runTest(1, {1, 2, 3, 4, 5}, 2, true, 3);

    // Test 2: Khong co chu trinh
    runTest(2, {1, 2, 3, 4, 5}, -1, false, -1);

    // Test 3: Chu trinh noi ve head (index 0)
    runTest(3, {10, 20, 30}, 0, true, 10);

    // Test 4: Tu khuyen (1 phan tu tro ve chinh no)
    runTest(4, {99}, 0, true, 99);

    // Test 5: Danh sach rong
    runTest(5, {}, -1, false, -1);

    std::cout << "All tests passed!\n";
    return 0;
}
