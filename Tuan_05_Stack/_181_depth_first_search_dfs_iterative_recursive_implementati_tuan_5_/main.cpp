#include <iostream>
#include <vector>
#include <stack>
#include <cassert>

// DFS de quy tu mot dinh bat dau
void dfsRecursiveHelper(int u, const std::vector<std::vector<int>>& adj,
                        std::vector<bool>& visited, std::vector<int>& order) {
    visited[u] = true;
    order.push_back(u);

    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (!visited[v]) {
            dfsRecursiveHelper(v, adj, visited, order);
        }
    }
}

std::vector<int> dfsRecursiveAll(int n, const std::vector<std::vector<int>>& adj, int start = 0) {
    std::vector<int> order;
    if (n <= 0) return order;

    std::vector<bool> visited(n, false);
    if (start >= 0 && start < n) {
        dfsRecursiveHelper(start, adj, visited, order);
    }
    // Duyet not cac thanh phan lien thong con lai (neu co)
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            dfsRecursiveHelper(i, adj, visited, order);
        }
    }
    return order;
}

// DFS khong de quy bang Stack (day dinh ke nguoc chieu de khop thu tu voi de quy)
void dfsIterativeComponent(int start, const std::vector<std::vector<int>>& adj,
                           std::vector<bool>& visited, std::vector<int>& order) {
    std::stack<int> st;
    st.push(start);

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        if (visited[u]) continue;
        visited[u] = true;
        order.push_back(u);

        for (int i = (int)adj[u].size() - 1; i >= 0; --i) {
            int v = adj[u][i];
            if (!visited[v]) {
                st.push(v);
            }
        }
    }
}

std::vector<int> dfsIterativeAll(int n, const std::vector<std::vector<int>>& adj, int start = 0) {
    std::vector<int> order;
    if (n <= 0) return order;

    std::vector<bool> visited(n, false);
    if (start >= 0 && start < n) {
        dfsIterativeComponent(start, adj, visited, order);
    }
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            dfsIterativeComponent(i, adj, visited, order);
        }
    }
    return order;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi vo huong lien thong co chu trinh (6 dinh: 0..5)
    int n1 = 6;
    std::vector<std::vector<int>> adj1(n1);
    adj1[0] = {1, 2};
    adj1[1] = {0, 3, 4};
    adj1[2] = {0, 4};
    adj1[3] = {1, 5};
    adj1[4] = {1, 2, 5};
    adj1[5] = {3, 4};

    std::vector<int> expected1 = {0, 1, 3, 5, 4, 2};
    std::vector<int> rec1 = dfsRecursiveAll(n1, adj1, 0);
    std::vector<int> itr1 = dfsIterativeAll(n1, adj1, 0);

    std::cout << "Test 1 (Connected cyclic graph, 6 vertices):\n";
    std::cout << "  Input: 6 vertices, edges (0-1,0-2,1-3,1-4,2-4,3-5,4-5), start = 0\n";
    std::cout << "  Output (Recursive): "; printVector(rec1); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr1); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected1); std::cout << "\n";
    assert(rec1 == expected1);
    assert(itr1 == expected1);

    // Test 2: Do thi rong va do thi 1 dinh (co canh khuyen)
    std::vector<std::vector<int>> adjEmpty;
    std::vector<std::vector<int>> adjSingle(1);
    adjSingle[0].push_back(0); // canh khuyen 0 -> 0

    std::vector<int> expectedEmpty;
    std::vector<int> expectedSingle = {0};

    std::vector<int> recEmpty = dfsRecursiveAll(0, adjEmpty, 0);
    std::vector<int> itrEmpty = dfsIterativeAll(0, adjEmpty, 0);
    std::vector<int> recSingle = dfsRecursiveAll(1, adjSingle, 0);
    std::vector<int> itrSingle = dfsIterativeAll(1, adjSingle, 0);

    std::cout << "Test 2 (Empty graph and 1-vertex self-loop graph):\n";
    std::cout << "  Input: n = 0, and n = 1 with self-loop (0->0)\n";
    std::cout << "  Output Empty:  "; printVector(itrEmpty); std::cout << "\n";
    std::cout << "  Output Single: "; printVector(itrSingle); std::cout << "\n";
    std::cout << "  Expected:      [] and [0]\n";
    assert(recEmpty == expectedEmpty && itrEmpty == expectedEmpty);
    assert(recSingle == expectedSingle && itrSingle == expectedSingle);

    // Test 3: Do thi khong lien thong (3 thanh phan: {0,1,2}, {3,4}, {5})
    int n3 = 6;
    std::vector<std::vector<int>> adj3(n3);
    adj3[0] = {1};
    adj3[1] = {0, 2};
    adj3[2] = {1};
    adj3[3] = {4};
    adj3[4] = {3};
    // dinh 5 co lap

    std::vector<int> expected3 = {0, 1, 2, 3, 4, 5};
    std::vector<int> rec3 = dfsRecursiveAll(n3, adj3, 0);
    std::vector<int> itr3 = dfsIterativeAll(n3, adj3, 0);

    std::cout << "Test 3 (Disconnected graph with 3 components):\n";
    std::cout << "  Input: components {0-1-2}, {3-4}, {5}, start = 0\n";
    std::cout << "  Output (Recursive): "; printVector(rec3); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr3); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected3); std::cout << "\n";
    assert(rec3 == expected3);
    assert(itr3 == expected3);

    std::cout << "All tests passed!\n";
    return 0;
}
