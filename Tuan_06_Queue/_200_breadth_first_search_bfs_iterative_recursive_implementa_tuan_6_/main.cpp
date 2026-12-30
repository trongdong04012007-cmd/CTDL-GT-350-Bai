#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// Duyet BFS theo cach lap (Iterative) xu ly ca do thi khong lien thong
vector<int> bfsIterative(int n, const vector<vector<int> >& adj) {
    vector<int> order;
    if (n <= 0) {
        return order;
    }

    vector<bool> visited(n, false);
    queue<int> q;

    for (int start = 0; start < n; ++start) {
        if (visited[start]) {
            continue;
        }
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i];
                if (v >= 0 && v < n && !visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
    return order;
}

// Ham de quy ho tro duyet BFS cho mot thanh phan lien thong
void bfsRecursiveHelper(const vector<vector<int> >& adj, queue<int>& q,
                        vector<bool>& visited, vector<int>& order) {
    if (q.empty()) {
        return;
    }

    int u = q.front();
    q.pop();
    order.push_back(u);

    int n = static_cast<int>(adj.size());
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (v >= 0 && v < n && !visited[v]) {
            visited[v] = true;
            q.push(v);
        }
    }

    bfsRecursiveHelper(adj, q, visited, order);
}

// Duyet BFS theo cach de quy (Recursive) xu ly ca do thi khong lien thong
vector<int> bfsRecursive(int n, const vector<vector<int> >& adj) {
    vector<int> order;
    if (n <= 0) {
        return order;
    }

    vector<bool> visited(n, false);
    queue<int> q;

    for (int start = 0; start < n; ++start) {
        if (!visited[start]) {
            visited[start] = true;
            q.push(start);
            bfsRecursiveHelper(adj, q, visited, order);
        }
    }
    return order;
}

void printVector(const vector<int>& vec) {
    cout << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << vec[i];
    }
    cout << "]";
}

int main() {
    // Test 1: Do thi co huong/vo huong lien thong 7 dinh (0..6)
    {
        int n = 7;
        vector<vector<int> > adj(n);
        adj[0].push_back(1);
        adj[0].push_back(2);
        adj[1].push_back(0);
        adj[1].push_back(3);
        adj[1].push_back(4);
        adj[2].push_back(0);
        adj[2].push_back(5);
        adj[2].push_back(6);
        adj[3].push_back(1);
        adj[4].push_back(1);
        adj[5].push_back(2);
        adj[6].push_back(2);

        vector<int> expected;
        expected.push_back(0);
        expected.push_back(1);
        expected.push_back(2);
        expected.push_back(3);
        expected.push_back(4);
        expected.push_back(5);
        expected.push_back(6);

        vector<int> outIter = bfsIterative(n, adj);
        vector<int> outRec = bfsRecursive(n, adj);

        cout << "Test 1:\n";
        cout << "  Input: 7 vertices tree-like undirected graph\n";
        cout << "  Output (Iterative): ";
        printVector(outIter);
        cout << "\n  Output (Recursive): ";
        printVector(outRec);
        cout << "\n  Expected:           ";
        printVector(expected);
        cout << "\n";

        assert(outIter == expected);
        assert(outRec == expected);
    }

    // Test 2: Do thi khong lien thong co chu trinh va self-loop
    {
        int n = 6;
        vector<vector<int> > adj(n);
        // Thanh phan 1: 0 - 1 - 2 - 0 (kem self-loop 1-1)
        adj[0].push_back(1);
        adj[0].push_back(2);
        adj[1].push_back(1);
        adj[1].push_back(0);
        adj[1].push_back(2);
        adj[2].push_back(0);
        adj[2].push_back(1);
        // Thanh phan 2: dinh co lap 3
        // Thanh phan 3: 4 - 5
        adj[4].push_back(5);
        adj[5].push_back(4);

        vector<int> expected;
        expected.push_back(0);
        expected.push_back(1);
        expected.push_back(2);
        expected.push_back(3);
        expected.push_back(4);
        expected.push_back(5);

        vector<int> outIter = bfsIterative(n, adj);
        vector<int> outRec = bfsRecursive(n, adj);

        cout << "Test 2:\n";
        cout << "  Input: Disconnected graph (n=6) with cycle, self-loop, isolated node\n";
        cout << "  Output (Iterative): ";
        printVector(outIter);
        cout << "\n  Output (Recursive): ";
        printVector(outRec);
        cout << "\n  Expected:           ";
        printVector(expected);
        cout << "\n";

        assert(outIter == expected);
        assert(outRec == expected);
    }

    // Test 3: Truong hop bien - do thi rong (n=0) va do thi 1 dinh (n=1)
    {
        vector<vector<int> > adjEmpty;
        vector<int> expectedEmpty;
        vector<int> outIterEmpty = bfsIterative(0, adjEmpty);
        vector<int> outRecEmpty = bfsRecursive(0, adjEmpty);

        vector<vector<int> > adjOne(1);
        vector<int> expectedOne(1, 0);
        vector<int> outIterOne = bfsIterative(1, adjOne);
        vector<int> outRecOne = bfsRecursive(1, adjOne);

        cout << "Test 3:\n";
        cout << "  Input: Empty graph (n=0) and Single vertex graph (n=1)\n";
        cout << "  Output (n=0): ";
        printVector(outIterEmpty);
        cout << ", Output (n=1): ";
        printVector(outIterOne);
        cout << "\n  Expected (n=0): [], Expected (n=1): [0]\n";

        assert(outIterEmpty == expectedEmpty);
        assert(outRecEmpty == expectedEmpty);
        assert(outIterOne == expectedOne);
        assert(outRecOne == expectedOne);
    }

    cout << "All tests passed!\n";
    return 0;
}
