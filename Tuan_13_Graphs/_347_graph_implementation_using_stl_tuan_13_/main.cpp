#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <cassert>

// Cai dat do thi su dung C++ STL (std::vector, std::pair, std::queue)
class STLGraph {
private:
    int V;
    bool directed;
    std::vector<std::vector<std::pair<int, int> > > adj;

    void dfsHelper(int u, std::vector<bool>& visited, std::vector<int>& order) const {
        visited[u] = true;
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            if (!visited[v]) {
                dfsHelper(v, visited, order);
            }
        }
    }

    bool removeDirectedEdge(int u, int v) {
        std::vector<std::pair<int, int> >& list = adj[u];
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].first == v) {
                list.erase(list.begin() + static_cast<long>(i));
                return true;
            }
        }
        return false;
    }

public:
    STLGraph(int vertices, bool isDirected)
        : V(vertices), directed(isDirected), adj(vertices) {}

    void addEdge(int u, int v, int weight = 1) {
        assert(u >= 0 && u < V && v >= 0 && v < V);
        adj[u].push_back(std::make_pair(v, weight));
        if (!directed && u != v) {
            adj[v].push_back(std::make_pair(u, weight));
        }
    }

    bool removeEdge(int u, int v) {
        if (u < 0 || u >= V || v < 0 || v >= V) return false;
        bool removed = removeDirectedEdge(u, v);
        if (!directed && u != v) {
            removed = removeDirectedEdge(v, u) || removed;
        }
        return removed;
    }

    bool hasEdge(int u, int v) const {
        if (u < 0 || u >= V || v < 0 || v >= V) return false;
        for (size_t i = 0; i < adj[u].size(); ++i) {
            if (adj[u][i].first == v) return true;
        }
        return false;
    }

    int getWeight(int u, int v) const {
        for (size_t i = 0; i < adj[u].size(); ++i) {
            if (adj[u][i].first == v) return adj[u][i].second;
        }
        return 0;
    }

    // Duyet theo chieu rong (BFS) bang std::queue
    std::vector<int> bfs(int start) const {
        std::vector<int> order;
        if (start < 0 || start >= V) return order;

        std::vector<bool> visited(V, false);
        std::queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return order;
    }

    // Duyet theo chieu sau (DFS)
    std::vector<int> dfs(int start) const {
        std::vector<int> order;
        if (start < 0 || start >= V) return order;
        std::vector<bool> visited(V, false);
        dfsHelper(start, visited, order);
        return order;
    }

    int numVertices() const { return V; }
};

static void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi co huong co trong so - kiem tra BFS, DFS va trong so
    {
        STLGraph g(6, true);
        g.addEdge(0, 1, 7);
        g.addEdge(0, 2, 3);
        g.addEdge(1, 3, 2);
        g.addEdge(2, 4, 5);
        g.addEdge(4, 5, 1);

        std::vector<int> bfsOrder = g.bfs(0);
        std::vector<int> dfsOrder = g.dfs(0);

        std::cout << "Test 1 | Input: Directed weighted graph V=6, E=5\n";
        std::cout << "Output: BFS=";
        printVec(bfsOrder);
        std::cout << ", DFS=";
        printVec(dfsOrder);
        std::cout << "\nExpected: BFS=[0, 1, 2, 3, 4, 5], DFS=[0, 1, 3, 2, 4, 5]\n\n";

        std::vector<int> expBfs = {0, 1, 2, 3, 4, 5};
        std::vector<int> expDfs = {0, 1, 3, 2, 4, 5};
        assert(bfsOrder == expBfs);
        assert(dfsOrder == expDfs);
        assert(g.hasEdge(0, 2) && g.getWeight(0, 2) == 3);
        assert(!g.hasEdge(2, 0));
    }

    // Test 2: Do thi vo huong va thao tac xoa canh removeEdge
    {
        STLGraph g(4, false);
        g.addEdge(0, 1);
        g.addEdge(1, 2);
        g.addEdge(2, 3);
        g.addEdge(0, 3);

        assert(g.hasEdge(0, 3) && g.hasEdge(3, 0));
        bool removed = g.removeEdge(0, 3);
        std::vector<int> bfsOrder = g.bfs(0);

        std::cout << "Test 2 | Input: Undirected graph V=4, remove edge (0,3)\n";
        std::cout << "Output: removed=" << (removed ? "true" : "false") << ", BFS=";
        printVec(bfsOrder);
        std::cout << "\nExpected: removed=true, BFS=[0, 1, 2, 3]\n\n";

        assert(removed);
        assert(!g.hasEdge(0, 3) && !g.hasEdge(3, 0));
        std::vector<int> expBfs = {0, 1, 2, 3};
        assert(bfsOrder == expBfs);
        assert(!g.removeEdge(0, 3)); // xoa lai lan 2 phai tra ve false
    }

    // Test 3: Do thi khong lien thong & do thi 1 dinh
    {
        STLGraph g(5, false);
        g.addEdge(0, 1);
        g.addEdge(2, 3);
        g.addEdge(3, 4);

        std::vector<int> bfs0 = g.bfs(0);
        std::vector<int> bfs2 = g.bfs(2);

        std::cout << "Test 3a | Input: Disconnected undirected graph {0,1} and {2,3,4}\n";
        std::cout << "Output: BFS(0)=";
        printVec(bfs0);
        std::cout << ", BFS(2)=";
        printVec(bfs2);
        std::cout << "\nExpected: BFS(0)=[0, 1], BFS(2)=[2, 3, 4]\n";

        std::vector<int> exp0 = {0, 1};
        std::vector<int> exp2 = {2, 3, 4};
        assert(bfs0 == exp0);
        assert(bfs2 == exp2);

        STLGraph g1(1, true);
        std::vector<int> bfsSingle = g1.bfs(0);
        std::cout << "Test 3b | Input: Single vertex V=1\n";
        std::cout << "Output: BFS(0)=";
        printVec(bfsSingle);
        std::cout << " | Expected: [0]\n\n";
        assert(bfsSingle.size() == 1 && bfsSingle[0] == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
