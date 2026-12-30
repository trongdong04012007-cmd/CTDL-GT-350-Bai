#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

struct Edge {
    int u;
    int v;
    long long w;
};

static const long long INF = 1000000000000000000LL; // 10^18

// Thuat toan Bellman-Ford tim duong di ngan nhat tu mot dinh nguon src
// Tra ve false neu phat hien chu trinh am di toi duoc tu src
bool bellmanFord(int V, const std::vector<Edge>& edges, int src,
                 std::vector<long long>& dist, std::vector<int>& parent) {
    dist.assign(V, INF);
    parent.assign(V, -1);

    if (V <= 0 || src < 0 || src >= V) {
        return true;
    }

    dist[src] = 0;

    // Noi long (relax) tat ca cac canh V - 1 lan
    for (int i = 0; i < V - 1; ++i) {
        bool updated = false;
        for (size_t j = 0; j < edges.size(); ++j) {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                updated = true;
            }
        }
        // Neu khong co cap nhat nao trong vong lap nay thi co the dung som
        if (!updated) break;
    }

    // Kiem tra lan thu V de phat hien chu trinh am
    for (size_t j = 0; j < edges.size(); ++j) {
        int u = edges[j].u;
        int v = edges[j].v;
        long long w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return false;
        }
    }

    return true;
}

std::vector<int> reconstructPath(int src, int target, const std::vector<int>& parent) {
    std::vector<int> path;
    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
        if (cur == src) break;
    }
    if (path.empty() || path.back() != src) {
        path.clear();
        return path;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

static void printDistances(const std::vector<long long>& dist) {
    std::cout << "[";
    for (size_t i = 0; i < dist.size(); ++i) {
        if (i > 0) std::cout << ", ";
        if (dist[i] == INF) std::cout << "INF";
        else std::cout << dist[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi co trong so am nhung khong co chu trinh am
    {
        int V = 5;
        std::vector<Edge> edges;
        edges.push_back({0, 1, -1});
        edges.push_back({0, 2, 4});
        edges.push_back({1, 2, 3});
        edges.push_back({1, 3, 2});
        edges.push_back({1, 4, 2});
        edges.push_back({3, 2, 5});
        edges.push_back({3, 1, 1});
        edges.push_back({4, 3, -3});

        std::vector<long long> dist;
        std::vector<int> parent;
        bool ok = bellmanFord(V, edges, 0, dist, parent);
        std::vector<int> pathTo3 = reconstructPath(0, 3, parent);

        std::cout << "Test 1 | Input: V=5, E=8, src=0 (with negative edges, no neg cycle)\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << ", dist=";
        printDistances(dist);
        std::cout << "\nExpected: ok=true, dist=[0, -1, 2, -2, 1]\n\n";

        assert(ok);
        std::vector<long long> expectedDist = {0, -1, 2, -2, 1};
        assert(dist == expectedDist);
        std::vector<int> expectedPath = {0, 1, 4, 3};
        assert(pathTo3 == expectedPath);
    }

    // Test 2: Do thi co chu trinh am di toi duoc tu dinh nguon
    {
        int V = 4;
        std::vector<Edge> edges;
        edges.push_back({0, 1, 1});
        edges.push_back({1, 2, -1});
        edges.push_back({2, 3, -1});
        edges.push_back({3, 1, -1}); // chu trinh 1 -> 2 -> 3 -> 1 co tong -3

        std::vector<long long> dist;
        std::vector<int> parent;
        bool ok = bellmanFord(V, edges, 0, dist, parent);

        std::cout << "Test 2 | Input: V=4, E=4, src=0 (negative cycle 1->2->3->1)\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false")
                  << " | Expected: ok=false\n\n";
        assert(!ok);
    }

    // Test 3: Do thi khong lien thong va do thi 1 dinh
    {
        int V = 4;
        std::vector<Edge> edges;
        edges.push_back({0, 1, 5});
        edges.push_back({2, 3, -2}); // thanh phan {2, 3} tach biet khoi dinh 0

        std::vector<long long> dist;
        std::vector<int> parent;
        bool ok = bellmanFord(V, edges, 0, dist, parent);

        std::cout << "Test 3a | Input: Disconnected V=4, E=2, src=0\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << ", dist=";
        printDistances(dist);
        std::cout << "\nExpected: ok=true, dist=[0, 5, INF, INF]\n";

        assert(ok);
        assert(dist[0] == 0 && dist[1] == 5 && dist[2] == INF && dist[3] == INF);

        std::vector<Edge> emptyEdges;
        ok = bellmanFord(1, emptyEdges, 0, dist, parent);
        std::cout << "Test 3b | Input: Single vertex V=1, E=0, src=0\n";
        std::cout << "Output: ok=" << (ok ? "true" : "false") << ", dist=";
        printDistances(dist);
        std::cout << "\nExpected: ok=true, dist=[0]\n\n";

        assert(ok);
        assert(dist.size() == 1 && dist[0] == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
