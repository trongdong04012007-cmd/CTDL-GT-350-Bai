#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Dai dien cho mot canh ke (dinh dich va trong so)
struct Edge {
    int dest;
    int weight;

    Edge(int d, int w) : dest(d), weight(w) {}

    bool operator==(const Edge& other) const {
        return dest == other.dest && weight == other.weight;
    }
};

// Lop Graph su dung STL vector<vector<Edge>> (tuong duong ArrayList<ArrayList<Edge>> trong Java Collections)
class Graph {
private:
    int numVertices;
    bool directed;
    std::vector<std::vector<Edge> > adjList;

public:
    Graph(int n, bool isDirected)
        : numVertices(n), directed(isDirected), adjList(n) {}

    // Them canh tu u toi v voi trong so w (mac dinh = 1 cho do thi khong trong so)
    void addEdge(int u, int v, int w = 1) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            return;
        }
        adjList[u].push_back(Edge(v, w));
        // Neu la do thi vo huong va khong phai khuyen, them canh nguoc lai
        if (!directed && u != v) {
            adjList[v].push_back(Edge(u, w));
        }
    }

    int getNumVertices() const {
        return numVertices;
    }

    bool isDirected() const {
        return directed;
    }

    const std::vector<Edge>& getNeighbors(int u) const {
        return adjList[u];
    }

    int countEdges() const {
        int total = 0;
        for (int i = 0; i < numVertices; ++i) {
            total += static_cast<int>(adjList[i].size());
        }
        return total;
    }

    std::string toString(bool showWeights) const {
        std::ostringstream oss;
        for (int i = 0; i < numVertices; ++i) {
            oss << i << " -> [";
            for (size_t j = 0; j < adjList[i].size(); ++j) {
                if (j > 0) {
                    oss << ", ";
                }
                if (showWeights) {
                    oss << "(" << adjList[i][j].dest << ", w=" << adjList[i][j].weight << ")";
                } else {
                    oss << adjList[i][j].dest;
                }
            }
            oss << "]";
            if (i + 1 < numVertices) {
                oss << "; ";
            }
        }
        return oss.str();
    }
};

int main() {
    // Test 1: Do thi co huong khong trong so (6 dinh, 7 canh)
    {
        Graph g(6, true);
        g.addEdge(0, 1);
        g.addEdge(1, 2);
        g.addEdge(2, 0);
        g.addEdge(2, 1);
        g.addEdge(3, 2);
        g.addEdge(4, 5);
        g.addEdge(5, 4);

        std::string output = g.toString(false);
        std::string expected =
            "0 -> [1]; 1 -> [2]; 2 -> [0, 1]; 3 -> [2]; 4 -> [5]; 5 -> [4]";

        std::cout << "Test 1 (Directed unweighted graph)\n";
        std::cout << "Input   : n=6, directed=true, edges=[(0,1),(1,2),(2,0),(2,1),(3,2),(4,5),(5,4)]\n";
        std::cout << "Output  : " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(g.getNumVertices() == 6);
        assert(g.countEdges() == 7);
        assert(output == expected);
    }

    // Test 2: Do thi vo huong co trong so (5 dinh, 5 canh)
    {
        Graph g(5, false);
        g.addEdge(0, 1, 6);
        g.addEdge(1, 2, 7);
        g.addEdge(2, 0, 5);
        g.addEdge(2, 1, 4);
        g.addEdge(3, 4, 10);

        std::string output = g.toString(true);
        std::string expected =
            "0 -> [(1, w=6), (2, w=5)]; "
            "1 -> [(0, w=6), (2, w=7), (2, w=4)]; "
            "2 -> [(1, w=7), (0, w=5), (1, w=4)]; "
            "3 -> [(4, w=10)]; "
            "4 -> [(3, w=10)]";

        std::cout << "Test 2 (Undirected weighted graph)\n";
        std::cout << "Input   : n=5, directed=false, edges=[(0,1,6),(1,2,7),(2,0,5),(2,1,4),(3,4,10)]\n";
        std::cout << "Output  : " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(g.getNumVertices() == 5);
        assert(g.countEdges() == 10);
        assert(output == expected);
    }

    // Test 3: Truong hop bien (do thi rong va do thi 1 dinh co khuyen)
    {
        Graph emptyGraph(0, true);
        Graph singleGraph(1, false);
        singleGraph.addEdge(0, 0, 3);

        std::ostringstream oss;
        oss << "empty_n=" << emptyGraph.getNumVertices()
            << ", single=" << singleGraph.toString(true);
        std::string output = oss.str();
        std::string expected = "empty_n=0, single=0 -> [(0, w=3)]";

        std::cout << "Test 3 (Edge cases: empty graph and 1-vertex self-loop)\n";
        std::cout << "Input   : emptyGraph(0), singleGraph(1) with edge (0,0,3)\n";
        std::cout << "Output  : " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(emptyGraph.countEdges() == 0);
        assert(singleGraph.countEdges() == 1);
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}
