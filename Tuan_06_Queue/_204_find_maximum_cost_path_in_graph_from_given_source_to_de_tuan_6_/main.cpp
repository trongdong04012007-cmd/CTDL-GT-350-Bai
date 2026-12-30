#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct Edge {
    int to;
    int weight;
};

struct PathState {
    int node;
    long long cost;
    vector<bool> visited;
};

// Tim chi phi lon nhat cua duong di don (khong lap dinh) tu src den dest bang BFS
// Tra ve pair(found, maxCost)
pair<bool, long long> findMaxCostPathBFS(int n, const vector<vector<Edge> >& adj,
                                           int src, int dest) {
    if (n <= 0 || src < 0 || src >= n || dest < 0 || dest >= n) {
        return make_pair(false, 0LL);
    }

    bool found = false;
    long long maxCost = LLONG_MIN;

    queue<PathState> q;
    PathState start;
    start.node = src;
    start.cost = 0;
    start.visited.assign(n, false);
    start.visited[src] = true;
    q.push(start);

    while (!q.empty()) {
        PathState cur = q.front();
        q.pop();

        if (cur.node == dest) {
            if (!found || cur.cost > maxCost) {
                maxCost = cur.cost;
                found = true;
            }
            // Khong mo rong tiep tu dest vi moi duong di don deu ket thuc tai dest
            continue;
        }

        for (size_t i = 0; i < adj[cur.node].size(); ++i) {
            const Edge& e = adj[cur.node][i];
            if (e.to >= 0 && e.to < n && !cur.visited[e.to]) {
                PathState nextState;
                nextState.node = e.to;
                nextState.cost = cur.cost + e.weight;
                nextState.visited = cur.visited;
                nextState.visited[e.to] = true;
                q.push(nextState);
            }
        }
    }

    return make_pair(found, found ? maxCost : 0LL);
}

void addUndirectedEdge(vector<vector<Edge> >& adj, int u, int v, int w) {
    Edge e1 = {v, w};
    Edge e2 = {u, w};
    adj[u].push_back(e1);
    if (u != v) {
        adj[v].push_back(e2);
    }
}

int main() {
    // Test 1: Do thi vo huong co chu trinh va trong so duong
    {
        int n = 5;
        vector<vector<Edge> > adj(n);
        addUndirectedEdge(adj, 0, 1, 10);
        addUndirectedEdge(adj, 0, 2, 3);
        addUndirectedEdge(adj, 1, 2, 4);
        addUndirectedEdge(adj, 1, 3, 5);
        addUndirectedEdge(adj, 2, 3, 8);
        addUndirectedEdge(adj, 2, 4, 2);
        addUndirectedEdge(adj, 3, 4, 6);

        // Duong di don lon nhat: 0 -> 1 -> 2 -> 3 -> 4 = 10 + 4 + 8 + 6 = 28
        pair<bool, long long> out = findMaxCostPathBFS(n, adj, 0, 4);

        cout << "Test 1:\n";
        cout << "  Input: 5-vertex undirected weighted graph, src=0, dest=4\n";
        cout << "  Output: found=" << (out.first ? "true" : "false")
             << ", maxCost=" << out.second << "\n";
        cout << "  Expected: found=true, maxCost=28\n";
        assert(out.first == true);
        assert(out.second == 28);
    }

    // Test 2: Do thi co trong so am (bao gom ca truong hop tong chi phi am)
    {
        int n1 = 4;
        vector<vector<Edge> > adj1(n1);
        addUndirectedEdge(adj1, 0, 1, -2);
        addUndirectedEdge(adj1, 0, 2, 4);
        addUndirectedEdge(adj1, 1, 2, 10);
        addUndirectedEdge(adj1, 1, 3, 5);
        addUndirectedEdge(adj1, 2, 3, -1);
        // 0 -> 2 -> 1 -> 3 = 4 + 10 + 5 = 19
        pair<bool, long long> out1 = findMaxCostPathBFS(n1, adj1, 0, 3);

        int n2 = 3;
        vector<vector<Edge> > adj2(n2);
        addUndirectedEdge(adj2, 0, 1, -5);
        addUndirectedEdge(adj2, 1, 2, -3);
        pair<bool, long long> out2 = findMaxCostPathBFS(n2, adj2, 0, 2);

        cout << "Test 2:\n";
        cout << "  Input: Graphs with negative edge weights\n";
        cout << "  Output: g1=(found=" << out1.first << ", cost=" << out1.second
             << "), g2=(found=" << out2.first << ", cost=" << out2.second << ")\n";
        cout << "  Expected: g1=(found=1, cost=19), g2=(found=1, cost=-8)\n";
        assert(out1.first == true && out1.second == 19);
        assert(out2.first == true && out2.second == -8);
    }

    // Test 3: Dich khong the toi duoc va nguon trung dich
    {
        int n = 4;
        vector<vector<Edge> > adj(n);
        addUndirectedEdge(adj, 0, 1, 7);
        addUndirectedEdge(adj, 2, 3, 9);

        pair<bool, long long> outUnreach = findMaxCostPathBFS(n, adj, 0, 3);
        pair<bool, long long> outSame = findMaxCostPathBFS(n, adj, 0, 0);

        cout << "Test 3:\n";
        cout << "  Input: Disconnected graph (0->3) and src==dest (0->0)\n";
        cout << "  Output: unreach=(" << outUnreach.first << ", " << outUnreach.second
             << "), same=(" << outSame.first << ", " << outSame.second << ")\n";
        cout << "  Expected: unreach=(0, 0), same=(1, 0)\n";
        assert(outUnreach.first == false);
        assert(outSame.first == true && outSame.second == 0);
    }

    cout << "All tests passed!\n";
    return 0;
}
