#include <iostream>
#include <vector>
#include <utility>
#include <climits>
#include <cassert>

static const int NO_EDGE = INT_MIN;

struct Edge {
    int u;
    int v;
    int w;
};

// Lop minh hoa cac khai niem va 3 cach bieu dien do thi:
// 1. Danh sach canh (Edge List)
// 2. Ma tran ke (Adjacency Matrix)
// 3. Danh sach ke (Adjacency List)
class GraphRepresentations {
private:
    int V;
    bool directed;
    std::vector<Edge> edgeList;
    std::vector<std::vector<int> > adjMatrix;
    std::vector<std::vector<std::pair<int, int> > > adjList;

public:
    GraphRepresentations(int vertices, bool isDirected)
        : V(vertices),
          directed(isDirected),
          adjMatrix(vertices, std::vector<int>(vertices, NO_EDGE)),
          adjList(vertices) {}

    // Them canh dong bo vao ca 3 cach bieu dien
    void addEdge(int u, int v, int weight = 1) {
        assert(u >= 0 && u < V && v >= 0 && v < V);

        Edge e = {u, v, weight};
        edgeList.push_back(e);

        adjMatrix[u][v] = weight;
        adjList[u].push_back(std::make_pair(v, weight));

        if (!directed && u != v) {
            adjMatrix[v][u] = weight;
            adjList[v].push_back(std::make_pair(u, weight));
        }
    }

    int numVertices() const { return V; }
    int numStoredEdges() const { return static_cast<int>(edgeList.size()); }
    bool isDirected() const { return directed; }

    // Bac ra (out-degree) tinh tu Danh sach ke
    int outDegree(int u) const {
        if (u < 0 || u >= V) return 0;
        return static_cast<int>(adjList[u].size());
    }

    // Bac vao (in-degree) tinh tu Ma tran ke
    int inDegree(int v) const {
        if (v < 0 || v >= V) return 0;
        int deg = 0;
        for (int i = 0; i < V; ++i) {
            if (adjMatrix[i][v] != NO_EDGE) {
                ++deg;
            }
        }
        return deg;
    }

    // Kiem tra tinh nhat quan giua Ma tran ke, Danh sach ke va Danh sach canh
    bool hasEdgeMatrix(int u, int v) const {
        return adjMatrix[u][v] != NO_EDGE;
    }

    bool hasEdgeList(int u, int v) const {
        for (size_t i = 0; i < adjList[u].size(); ++i) {
            if (adjList[u][i].first == v) return true;
        }
        return false;
    }

    int getWeightMatrix(int u, int v) const {
        return adjMatrix[u][v];
    }

    const std::vector<std::vector<int> >& getMatrix() const { return adjMatrix; }
    const std::vector<std::vector<std::pair<int, int> > >& getAdjList() const { return adjList; }
    const std::vector<Edge>& getEdgeList() const { return edgeList; }
};

static void printSummary(const GraphRepresentations& g, const char* label) {
    std::cout << label << " (V=" << g.numVertices()
              << ", E=" << g.numStoredEdges()
              << ", directed=" << (g.isDirected() ? "true" : "false") << ")\n";
    for (int u = 0; u < g.numVertices(); ++u) {
        std::cout << "  Vertex " << u << ": outDeg=" << g.outDegree(u)
                  << ", inDeg=" << g.inDegree(u) << ", neighbors=[";
        const std::vector<std::pair<int, int> >& nbrs = g.getAdjList()[u];
        for (size_t i = 0; i < nbrs.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << nbrs[i].first << "(w=" << nbrs[i].second << ")";
        }
        std::cout << "]\n";
    }
}

int main() {
    // Test 1: Do thi vo huong khong trong so (kiem tra tinh doi xung va bac dinh)
    {
        GraphRepresentations g(4, false);
        g.addEdge(0, 1);
        g.addEdge(0, 2);
        g.addEdge(1, 2);
        g.addEdge(2, 3);

        std::cout << "Test 1 | Input: Undirected unweighted graph V=4, E=4\n";
        printSummary(g, "Output");
        std::cout << "Expected: deg(2)=3, symmetric matrix\n\n";

        assert(g.numStoredEdges() == 4);
        assert(g.outDegree(0) == 2 && g.inDegree(0) == 2);
        assert(g.outDegree(2) == 3 && g.inDegree(2) == 3);
        assert(g.outDegree(3) == 1 && g.inDegree(3) == 1);
        assert(g.hasEdgeMatrix(3, 2) && g.hasEdgeList(3, 2));
        assert(!g.hasEdgeMatrix(0, 3) && !g.hasEdgeList(0, 3));
    }

    // Test 2: Do thi co huong co trong so (phan biet in-degree va out-degree)
    {
        GraphRepresentations g(4, true);
        g.addEdge(0, 1, 5);
        g.addEdge(0, 2, 10);
        g.addEdge(1, 3, -3);
        g.addEdge(2, 3, 2);

        std::cout << "Test 2 | Input: Directed weighted graph V=4, E=4\n";
        printSummary(g, "Output");
        std::cout << "Expected: outDeg(0)=2, inDeg(0)=0, inDeg(3)=2, w(1->3)=-3\n\n";

        assert(g.outDegree(0) == 2 && g.inDegree(0) == 0);
        assert(g.outDegree(3) == 0 && g.inDegree(3) == 2);
        assert(g.hasEdgeMatrix(1, 3) && g.getWeightMatrix(1, 3) == -3);
        assert(!g.hasEdgeMatrix(3, 1) && !g.hasEdgeList(3, 1));
    }

    // Test 3: Truong hop bien - do thi 0 canh va do thi rong
    {
        GraphRepresentations gIsolated(3, true);
        std::cout << "Test 3a | Input: Directed graph V=3, E=0 (isolated vertices)\n";
        printSummary(gIsolated, "Output");
        assert(gIsolated.numStoredEdges() == 0);
        for (int i = 0; i < 3; ++i) {
            assert(gIsolated.outDegree(i) == 0 && gIsolated.inDegree(i) == 0);
        }

        GraphRepresentations gEmpty(0, false);
        std::cout << "Test 3b | Input: Empty graph V=0\n";
        std::cout << "Output: V=" << gEmpty.numVertices()
                  << ", E=" << gEmpty.numStoredEdges() << " | Expected: V=0, E=0\n\n";
        assert(gEmpty.numVertices() == 0 && gEmpty.numStoredEdges() == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
