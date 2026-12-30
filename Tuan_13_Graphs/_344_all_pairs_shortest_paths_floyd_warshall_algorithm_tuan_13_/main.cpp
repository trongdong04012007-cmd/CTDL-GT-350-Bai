#include <iostream>
#include <vector>
#include <cassert>

static const long long INF = 1000000000000000LL; // 10^15

// Thuat toan Floyd-Warshall tim duong di ngan nhat giua moi cap dinh
// Tra ve false neu phat hien chu trinh am trong do thi
bool floydWarshall(int V, const std::vector<std::vector<long long> >& graph,
                   std::vector<std::vector<long long> >& dist,
                   std::vector<std::vector<int> >& nextHop) {
    dist = graph;
    nextHop.assign(V, std::vector<int>(V, -1));

    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (i == j) {
                dist[i][j] = 0;
                nextHop[i][j] = j;
            } else if (dist[i][j] < INF) {
                nextHop[i][j] = j;
            }
        }
    }

    // Quy hoach dong qua dinh trung gian k
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < V; ++j) {
                if (dist[k][j] == INF) continue;
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nextHop[i][j] = nextHop[i][k];
                }
            }
        }
    }

    // Phat hien chu trinh am tren duong cheo chinh
    for (int i = 0; i < V; ++i) {
        if (dist[i][i] < 0) {
            return false;
        }
    }
    return true;
}

std::vector<int> reconstructPath(int u, int v, const std::vector<std::vector<int> >& nextHop) {
    std::vector<int> path;
    if (nextHop[u][v] == -1) return path;
    path.push_back(u);
    int curr = u;
    while (curr != v) {
        curr = nextHop[curr][v];
        path.push_back(curr);
    }
    return path;
}

static void printMatrix(const std::vector<std::vector<long long> >& dist) {
    for (size_t i = 0; i < dist.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < dist[i].size(); ++j) {
            if (j > 0) std::cout << ", ";
            if (dist[i][j] >= INF / 2) std::cout << "INF";
            else std::cout << dist[i][j];
        }
        std::cout << "]\n";
    }
}

int main() {
    // Test 1: Do thi co huong co trong so am, khong co chu trinh am
    {
        int V = 4;
        std::vector<std::vector<long long> > g(V, std::vector<long long>(V, INF));
        g[0][2] = -2;
        g[1][0] = 4;
        g[1][2] = 3;
        g[2][3] = 2;
        g[3][1] = -1;

        std::vector<std::vector<long long> > dist;
        std::vector<std::vector<int> > nextHop;
        bool ok = floydWarshall(V, g, dist, nextHop);

        std::cout << "Test 1 | Input: V=4 directed weighted graph (no negative cycle)\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << "\n";
        printMatrix(dist);
        std::cout << "Expected: dist[0][1]=-1, dist[1][3]=1, dist[3][0]=3\n\n";

        assert(ok);
        assert(dist[0][0] == 0 && dist[0][1] == -1 && dist[0][2] == -2 && dist[0][3] == 0);
        assert(dist[1][0] == 4 && dist[1][1] == 0 && dist[1][2] == 2 && dist[1][3] == 4);
        assert(dist[2][0] == 5 && dist[2][1] == 1 && dist[2][2] == 0 && dist[2][3] == 2);
        assert(dist[3][0] == 3 && dist[3][1] == -1 && dist[3][2] == 1 && dist[3][3] == 0);

        std::vector<int> path = reconstructPath(0, 1, nextHop);
        std::vector<int> expectedPath = {0, 2, 3, 1};
        assert(path == expectedPath);
    }

    // Test 2: Do thi co chu trinh am
    {
        int V = 3;
        std::vector<std::vector<long long> > g(V, std::vector<long long>(V, INF));
        g[0][1] = 1;
        g[1][2] = -2;
        g[2][0] = -1; // tong chu trinh = -2

        std::vector<std::vector<long long> > dist;
        std::vector<std::vector<int> > nextHop;
        bool ok = floydWarshall(V, g, dist, nextHop);

        std::cout << "Test 2 | Input: V=3 graph with negative cycle 0->1->2->0\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << " | Expected: ok=false\n\n";
        assert(!ok);
    }

    // Test 3: Do thi khong lien thong va do thi 1 dinh
    {
        int V = 3;
        std::vector<std::vector<long long> > g(V, std::vector<long long>(V, INF));
        g[0][1] = 7;

        std::vector<std::vector<long long> > dist;
        std::vector<std::vector<int> > nextHop;
        bool ok = floydWarshall(V, g, dist, nextHop);

        std::cout << "Test 3a | Input: V=3 disconnected graph (only edge 0->1 weight 7)\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false")
                  << ", dist[0][1]=" << dist[0][1] << ", dist[0][2]=INF\n";
        assert(ok);
        assert(dist[0][1] == 7 && dist[0][2] == INF && dist[2][0] == INF);
        assert(reconstructPath(0, 2, nextHop).empty());

        std::vector<std::vector<long long> > g1(1, std::vector<long long>(1, INF));
        ok = floydWarshall(1, g1, dist, nextHop);
        std::cout << "Test 3b | Input: V=1 single vertex\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << ", dist[0][0]=" << dist[0][0]
                  << " | Expected: ok=true, dist[0][0]=0\n\n";
        assert(ok && dist[0][0] == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
