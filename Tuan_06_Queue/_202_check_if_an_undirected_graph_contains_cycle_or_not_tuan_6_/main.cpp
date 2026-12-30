#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

// Kiem tra do thi vo huong co chua chu trinh hay khong bang BFS
bool hasCycleBFS(int n, const vector<vector<int> >& adj) {
    if (n <= 0) {
        return false;
    }

    vector<bool> visited(n, false);

    // Xet tat ca cac thanh phan lien thong
    for (int start = 0; start < n; ++start) {
        if (visited[start]) {
            continue;
        }

        // Queue luu cap (dinh hien tai, dinh cha trong cay BFS)
        queue<pair<int, int> > q;
        visited[start] = true;
        q.push(make_pair(start, -1));

        while (!q.empty()) {
            int u = q.front().first;
            int parent = q.front().second;
            q.pop();

            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i];
                if (v < 0 || v >= n) {
                    continue;
                }
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(make_pair(v, u));
                } else if (v != parent) {
                    // Gap dinh da tham nhung khong phai dinh cha => ton tai chu trinh
                    return true;
                }
            }
        }
    }

    return false;
}

void addUndirectedEdge(vector<vector<int> >& adj, int u, int v) {
    adj[u].push_back(v);
    if (u != v) {
        adj[v].push_back(u);
    }
}

int main() {
    // Test 1: Do thi khong lien thong co chu trinh o thanh phan thu hai
    {
        int n = 7;
        vector<vector<int> > adj(n);
        // Thanh phan 1: cay 0-1-2
        addUndirectedEdge(adj, 0, 1);
        addUndirectedEdge(adj, 1, 2);
        // Thanh phan 2: chu trinh 3-4-5-6-3
        addUndirectedEdge(adj, 3, 4);
        addUndirectedEdge(adj, 4, 5);
        addUndirectedEdge(adj, 5, 6);
        addUndirectedEdge(adj, 6, 3);

        bool out = hasCycleBFS(n, adj);
        bool expected = true;

        cout << "Test 1:\n";
        cout << "  Input: Disconnected graph (n=7), component {3,4,5,6} forms a cycle\n";
        cout << "  Output: " << (out ? "true" : "false") << "\n";
        cout << "  Expected: " << (expected ? "true" : "false") << "\n";
        assert(out == expected);
    }

    // Test 2: Rung (Forest) gom nhieu cay, khong co chu trinh
    {
        int n = 6;
        vector<vector<int> > adj(n);
        addUndirectedEdge(adj, 0, 1);
        addUndirectedEdge(adj, 0, 2);
        addUndirectedEdge(adj, 3, 4);
        addUndirectedEdge(adj, 4, 5);

        bool out = hasCycleBFS(n, adj);
        bool expected = false;

        cout << "Test 2:\n";
        cout << "  Input: Acyclic forest (n=6): {0-1, 0-2} and {3-4-5}\n";
        cout << "  Output: " << (out ? "true" : "false") << "\n";
        cout << "  Expected: " << (expected ? "true" : "false") << "\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien - do thi rong, 1 dinh khong canh, va 1 dinh co self-loop
    {
        vector<vector<int> > adjEmpty;
        bool outEmpty = hasCycleBFS(0, adjEmpty);

        vector<vector<int> > adjSingle(1);
        bool outSingle = hasCycleBFS(1, adjSingle);

        vector<vector<int> > adjLoop(1);
        addUndirectedEdge(adjLoop, 0, 0);
        bool outLoop = hasCycleBFS(1, adjLoop);

        cout << "Test 3:\n";
        cout << "  Input: Empty (n=0), Single node no edge (n=1), Single node self-loop (0-0)\n";
        cout << "  Output: empty=" << (outEmpty ? "true" : "false")
             << ", single=" << (outSingle ? "true" : "false")
             << ", selfLoop=" << (outLoop ? "true" : "false") << "\n";
        cout << "  Expected: empty=false, single=false, selfLoop=true\n";

        assert(outEmpty == false);
        assert(outSingle == false);
        assert(outLoop == true);
    }

    cout << "All tests passed!\n";
    return 0;
}
