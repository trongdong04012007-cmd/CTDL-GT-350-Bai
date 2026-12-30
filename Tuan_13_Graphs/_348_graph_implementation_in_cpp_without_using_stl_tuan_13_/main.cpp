#include <iostream>
#include <cassert>

// Cai dat do thi trong C++ KHONG su dung thu vien STL
// Su dung danh sach lien ket don va mang dong cap phat thu cong

struct AdjNode {
    int dest;
    int weight;
    AdjNode* next;

    AdjNode(int d, int w, AdjNode* nxt) : dest(d), weight(w), next(nxt) {}
};

class ManualGraph {
private:
    int V;
    bool directed;
    AdjNode** head; // mang con tro toi danh sach ke cua tung dinh

    void insertDirected(int u, int v, int w) {
        // Chen vao cuoi danh sach de giu thu tu duyet tu nhien
        AdjNode* newNode = new AdjNode(v, w, nullptr);
        if (head[u] == nullptr) {
            head[u] = newNode;
            return;
        }
        AdjNode* curr = head[u];
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }

    bool removeDirected(int u, int v) {
        AdjNode* curr = head[u];
        AdjNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->dest == v) {
                if (prev == nullptr) {
                    head[u] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void dfsHelper(int u, bool* visited, int* order, int& count) const {
        visited[u] = true;
        order[count++] = u;
        AdjNode* curr = head[u];
        while (curr != nullptr) {
            if (!visited[curr->dest]) {
                dfsHelper(curr->dest, visited, order, count);
            }
            curr = curr->next;
        }
    }

public:
    ManualGraph(int vertices, bool isDirected) : V(vertices), directed(isDirected) {
        if (V > 0) {
            head = new AdjNode*[V];
            for (int i = 0; i < V; ++i) {
                head[i] = nullptr;
            }
        } else {
            head = nullptr;
        }
    }

    ~ManualGraph() {
        for (int i = 0; i < V; ++i) {
            AdjNode* curr = head[i];
            while (curr != nullptr) {
                AdjNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
        delete[] head;
    }

    ManualGraph(const ManualGraph&) = delete;
    ManualGraph& operator=(const ManualGraph&) = delete;

    void addEdge(int u, int v, int weight = 1) {
        assert(u >= 0 && u < V && v >= 0 && v < V);
        insertDirected(u, v, weight);
        if (!directed && u != v) {
            insertDirected(v, u, weight);
        }
    }

    bool removeEdge(int u, int v) {
        if (u < 0 || u >= V || v < 0 || v >= V) return false;
        bool ok = removeDirected(u, v);
        if (!directed && u != v) {
            ok = removeDirected(v, u) || ok;
        }
        return ok;
    }

    bool hasEdge(int u, int v) const {
        if (u < 0 || u >= V || v < 0 || v >= V) return false;
        AdjNode* curr = head[u];
        while (curr != nullptr) {
            if (curr->dest == v) return true;
            curr = curr->next;
        }
        return false;
    }

    int getWeight(int u, int v) const {
        if (u < 0 || u >= V || v < 0 || v >= V) return 0;
        AdjNode* curr = head[u];
        while (curr != nullptr) {
            if (curr->dest == v) return curr->weight;
            curr = curr->next;
        }
        return 0;
    }

    // Duyet BFS su dung hang doi cai dat bang mang dong thu cong
    int bfs(int start, int* orderOut) const {
        if (start < 0 || start >= V) return 0;
        bool* visited = new bool[V];
        int* queueArr = new int[V];
        for (int i = 0; i < V; ++i) visited[i] = false;

        int front = 0, rear = 0, count = 0;
        visited[start] = true;
        queueArr[rear++] = start;

        while (front < rear) {
            int u = queueArr[front++];
            orderOut[count++] = u;

            AdjNode* curr = head[u];
            while (curr != nullptr) {
                if (!visited[curr->dest]) {
                    visited[curr->dest] = true;
                    queueArr[rear++] = curr->dest;
                }
                curr = curr->next;
            }
        }

        delete[] queueArr;
        delete[] visited;
        return count;
    }

    // Duyet DFS khong dung STL
    int dfs(int start, int* orderOut) const {
        if (start < 0 || start >= V) return 0;
        bool* visited = new bool[V];
        for (int i = 0; i < V; ++i) visited[i] = false;

        int count = 0;
        dfsHelper(start, visited, orderOut, count);

        delete[] visited;
        return count;
    }
};

static void printArray(const int* arr, int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi co huong co trong so (khong dung STL)
    {
        ManualGraph g(5, true);
        g.addEdge(0, 1, 10);
        g.addEdge(0, 2, 20);
        g.addEdge(1, 3, -5);
        g.addEdge(2, 4, 15);

        int bfsOrder[5];
        int dfsOrder[5];
        int bfsLen = g.bfs(0, bfsOrder);
        int dfsLen = g.dfs(0, dfsOrder);

        std::cout << "Test 1 | Input: Directed weighted graph V=5, E=4\n";
        std::cout << "Output: BFS=";
        printArray(bfsOrder, bfsLen);
        std::cout << ", DFS=";
        printArray(dfsOrder, dfsLen);
        std::cout << "\nExpected: BFS=[0, 1, 2, 3, 4], DFS=[0, 1, 3, 2, 4]\n\n";

        int expBfs[5] = {0, 1, 2, 3, 4};
        int expDfs[5] = {0, 1, 3, 2, 4};
        assert(bfsLen == 5 && dfsLen == 5);
        for (int i = 0; i < 5; ++i) {
            assert(bfsOrder[i] == expBfs[i]);
            assert(dfsOrder[i] == expDfs[i]);
        }
        assert(g.hasEdge(1, 3) && g.getWeight(1, 3) == -5);
        assert(!g.hasEdge(3, 1));
    }

    // Test 2: Do thi vo huong va kiem tra xoa canh removeEdge
    {
        ManualGraph g(4, false);
        g.addEdge(0, 1);
        g.addEdge(1, 2);
        g.addEdge(2, 3);
        g.addEdge(0, 3);

        assert(g.hasEdge(0, 3) && g.hasEdge(3, 0));
        bool removed = g.removeEdge(1, 2);
        int bfsOrder[4];
        int bfsLen = g.bfs(0, bfsOrder);

        std::cout << "Test 2 | Input: Undirected graph V=4, removeEdge(1,2)\n";
        std::cout << "Output: removed=" << (removed ? "true" : "false") << ", BFS=";
        printArray(bfsOrder, bfsLen);
        std::cout << "\nExpected: removed=true, BFS=[0, 1, 3, 2]\n\n";

        assert(removed);
        assert(!g.hasEdge(1, 2) && !g.hasEdge(2, 1));
        int expBfs[4] = {0, 1, 3, 2};
        assert(bfsLen == 4);
        for (int i = 0; i < 4; ++i) {
            assert(bfsOrder[i] == expBfs[i]);
        }
    }

    // Test 3: Truong hop bien - do thi 1 dinh va do thi rong V=0
    {
        ManualGraph g1(1, false);
        int order[1];
        int len = g1.bfs(0, order);
        std::cout << "Test 3a | Input: Single vertex V=1\n";
        std::cout << "Output: BFS=";
        printArray(order, len);
        std::cout << " | Expected: [0]\n";
        assert(len == 1 && order[0] == 0);

        ManualGraph g0(0, true);
        int emptyLen = g0.bfs(0, order);
        std::cout << "Test 3b | Input: Empty graph V=0\n";
        std::cout << "Output: len=" << emptyLen << " | Expected: len=0\n\n";
        assert(emptyLen == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
