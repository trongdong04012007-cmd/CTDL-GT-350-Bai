#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

struct Edge {
    int u;
    int v;
    long long w;
};

// Phat hien chu trinh am trong toan bo do thi (ke ca do thi khong lien thong)
// Bang cach khoi tao dist[i] = 0 cho moi dinh (tuong duong them dinh nguon ao noi toi moi dinh voi trong so 0)
bool hasNegativeWeightCycle(int V, const std::vector<Edge>& edges, std::vector<int>& cycleOut) {
    cycleOut.clear();
    if (V <= 0) return false;

    std::vector<long long> dist(V, 0);
    std::vector<int> parent(V, -1);
    int lastUpdated = -1;

    // Chay V lan noi long: neu lan thu V van cap nhat duoc thi chac chan co chu trinh am
    for (int i = 0; i < V; ++i) {
        lastUpdated = -1;
        for (size_t j = 0; j < edges.size(); ++j) {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                lastUpdated = v;
            }
        }
        if (lastUpdated == -1) {
            return false;
        }
    }

    // Truy vet lai mot chu trinh am cu the tu lastUpdated
    int y = lastUpdated;
    for (int i = 0; i < V; ++i) {
        y = parent[y];
    }

    for (int cur = y; ; cur = parent[cur]) {
        cycleOut.push_back(cur);
        if (cur == y && cycleOut.size() > 1) break;
    }
    std::reverse(cycleOut.begin(), cycleOut.end());
    return true;
}

static void printCycle(const std::vector<int>& cycle) {
    std::cout << "[";
    for (size_t i = 0; i < cycle.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << cycle[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi lien thong co chu trinh am
    {
        int V = 4;
        std::vector<Edge> edges;
        edges.push_back({0, 1, 2});
        edges.push_back({1, 2, -4});
        edges.push_back({2, 3, 1});
        edges.push_back({3, 1, 1}); // 1 -> 2 -> 3 -> 1 co tong -2

        std::vector<int> cycle;
        bool hasNeg = hasNegativeWeightCycle(V, edges, cycle);

        std::cout << "Test 1 | Input: V=4 connected graph with cycle 1->2->3->1 (sum -2)\n";
        std::cout << "Output: hasNeg=" << (hasNeg ? "true" : "false") << ", cycle=";
        printCycle(cycle);
        std::cout << "\nExpected: hasNeg=true\n\n";

        assert(hasNeg);
        assert(cycle.size() >= 2 && cycle.front() == cycle.back());
    }

    // Test 2: Do thi khong lien thong - chu trinh am nam o thanh phan tach biet voi dinh 0
    {
        int V = 5;
        std::vector<Edge> edges;
        edges.push_back({0, 1, 3});
        edges.push_back({2, 3, -5});
        edges.push_back({3, 4, 2});
        edges.push_back({4, 2, 1}); // 2 -> 3 -> 4 -> 2 co tong -2

        std::vector<int> cycle;
        bool hasNeg = hasNegativeWeightCycle(V, edges, cycle);

        std::cout << "Test 2 | Input: V=5 disconnected graph, negative cycle in component {2,3,4}\n";
        std::cout << "Output: hasNeg=" << (hasNeg ? "true" : "false") << ", cycle=";
        printCycle(cycle);
        std::cout << "\nExpected: hasNeg=true\n\n";

        assert(hasNeg);
        assert(cycle.size() >= 2 && cycle.front() == cycle.back());
    }

    // Test 3: Do thi co canh am nhung KHONG co chu trinh am & truong hop rong
    {
        int V = 4;
        std::vector<Edge> edges;
        edges.push_back({0, 1, -2});
        edges.push_back({1, 2, -3});
        edges.push_back({2, 3, 4});
        edges.push_back({3, 0, 5}); // tong chu trinh = +4 > 0

        std::vector<int> cycle;
        bool hasNeg = hasNegativeWeightCycle(V, edges, cycle);

        std::cout << "Test 3a | Input: V=4 graph with negative edges but positive cycle (+4)\n";
        std::cout << "Output: hasNeg=" << (hasNeg ? "true" : "false") << " | Expected: hasNeg=false\n";
        assert(!hasNeg && cycle.empty());

        std::vector<Edge> emptyEdges;
        hasNeg = hasNegativeWeightCycle(0, emptyEdges, cycle);
        std::cout << "Test 3b | Input: Empty graph V=0\n";
        std::cout << "Output: hasNeg=" << (hasNeg ? "true" : "false") << " | Expected: hasNeg=false\n\n";
        assert(!hasNeg);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
