#include <iostream>
#include <cstdlib>
#include <cassert>

// Cai dat cau truc du lieu Do thi theo phong cach C thuan (struct + malloc/free)
// Bien dich tuong thich chuan C++11

struct AdjListNode {
    int dest;
    int weight;
    struct AdjListNode* next;
};

struct AdjList {
    struct AdjListNode* head;
    struct AdjListNode* tail;
};

struct Graph {
    int V;
    int directed;
    struct AdjList* array;
};

static struct AdjListNode* createAdjListNode(int dest, int weight) {
    struct AdjListNode* newNode =
        static_cast<struct AdjListNode*>(std::malloc(sizeof(struct AdjListNode)));
    assert(newNode != NULL);
    newNode->dest = dest;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int V, int directed) {
    struct Graph* graph = static_cast<struct Graph*>(std::malloc(sizeof(struct Graph)));
    assert(graph != NULL);
    graph->V = V;
    graph->directed = directed;

    if (V > 0) {
        graph->array =
            static_cast<struct AdjList*>(std::malloc(static_cast<size_t>(V) * sizeof(struct AdjList)));
        assert(graph->array != NULL);
        for (int i = 0; i < V; ++i) {
            graph->array[i].head = NULL;
            graph->array[i].tail = NULL;
        }
    } else {
        graph->array = NULL;
    }
    return graph;
}

static void appendDirectedEdge(struct Graph* graph, int src, int dest, int weight) {
    struct AdjListNode* newNode = createAdjListNode(dest, weight);
    if (graph->array[src].head == NULL) {
        graph->array[src].head = newNode;
        graph->array[src].tail = newNode;
    } else {
        graph->array[src].tail->next = newNode;
        graph->array[src].tail = newNode;
    }
}

void addEdge(struct Graph* graph, int src, int dest, int weight) {
    assert(graph != NULL && src >= 0 && src < graph->V && dest >= 0 && dest < graph->V);
    appendDirectedEdge(graph, src, dest, weight);
    if (!graph->directed && src != dest) {
        appendDirectedEdge(graph, dest, src, weight);
    }
}

static int removeDirectedEdge(struct Graph* graph, int src, int dest) {
    struct AdjListNode* curr = graph->array[src].head;
    struct AdjListNode* prev = NULL;
    while (curr != NULL) {
        if (curr->dest == dest) {
            if (prev == NULL) {
                graph->array[src].head = curr->next;
            } else {
                prev->next = curr->next;
            }
            if (curr == graph->array[src].tail) {
                graph->array[src].tail = prev;
            }
            std::free(curr);
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

int removeEdge(struct Graph* graph, int src, int dest) {
    if (graph == NULL || src < 0 || src >= graph->V || dest < 0 || dest >= graph->V) {
        return 0;
    }
    int ok = removeDirectedEdge(graph, src, dest);
    if (!graph->directed && src != dest) {
        ok = removeDirectedEdge(graph, dest, src) || ok;
    }
    return ok;
}

int hasEdge(const struct Graph* graph, int src, int dest) {
    if (graph == NULL || src < 0 || src >= graph->V || dest < 0 || dest >= graph->V) {
        return 0;
    }
    struct AdjListNode* curr = graph->array[src].head;
    while (curr != NULL) {
        if (curr->dest == dest) return 1;
        curr = curr->next;
    }
    return 0;
}

int getEdgeWeight(const struct Graph* graph, int src, int dest) {
    if (graph == NULL || src < 0 || src >= graph->V || dest < 0 || dest >= graph->V) {
        return 0;
    }
    struct AdjListNode* curr = graph->array[src].head;
    while (curr != NULL) {
        if (curr->dest == dest) return curr->weight;
        curr = curr->next;
    }
    return 0;
}

int bfsGraph(const struct Graph* graph, int start, int* outOrder) {
    if (graph == NULL || start < 0 || start >= graph->V) return 0;

    int* visited = static_cast<int*>(std::calloc(static_cast<size_t>(graph->V), sizeof(int)));
    int* queueArr = static_cast<int*>(std::malloc(static_cast<size_t>(graph->V) * sizeof(int)));
    assert(visited != NULL && queueArr != NULL);

    int front = 0, rear = 0, count = 0;
    visited[start] = 1;
    queueArr[rear++] = start;

    while (front < rear) {
        int u = queueArr[front++];
        outOrder[count++] = u;

        struct AdjListNode* curr = graph->array[u].head;
        while (curr != NULL) {
            int v = curr->dest;
            if (!visited[v]) {
                visited[v] = 1;
                queueArr[rear++] = v;
            }
            curr = curr->next;
        }
    }

    std::free(queueArr);
    std::free(visited);
    return count;
}

static void dfsUtil(const struct Graph* graph, int u, int* visited, int* outOrder, int* count) {
    visited[u] = 1;
    outOrder[(*count)++] = u;
    struct AdjListNode* curr = graph->array[u].head;
    while (curr != NULL) {
        if (!visited[curr->dest]) {
            dfsUtil(graph, curr->dest, visited, outOrder, count);
        }
        curr = curr->next;
    }
}

int dfsGraph(const struct Graph* graph, int start, int* outOrder) {
    if (graph == NULL || start < 0 || start >= graph->V) return 0;
    int* visited = static_cast<int*>(std::calloc(static_cast<size_t>(graph->V), sizeof(int)));
    assert(visited != NULL);

    int count = 0;
    dfsUtil(graph, start, visited, outOrder, &count);

    std::free(visited);
    return count;
}

void destroyGraph(struct Graph* graph) {
    if (graph == NULL) return;
    for (int i = 0; i < graph->V; ++i) {
        struct AdjListNode* curr = graph->array[i].head;
        while (curr != NULL) {
            struct AdjListNode* nextNode = curr->next;
            std::free(curr);
            curr = nextNode;
        }
    }
    std::free(graph->array);
    std::free(graph);
}

static void printArr(const int* arr, int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Do thi vo huong khong trong so theo phong cach C
    {
        struct Graph* g = createGraph(5, 0);
        addEdge(g, 0, 1, 1);
        addEdge(g, 0, 4, 1);
        addEdge(g, 1, 2, 1);
        addEdge(g, 1, 3, 1);
        addEdge(g, 1, 4, 1);
        addEdge(g, 2, 3, 1);
        addEdge(g, 3, 4, 1);

        int bfsOut[5], dfsOut[5];
        int bfsLen = bfsGraph(g, 0, bfsOut);
        int dfsLen = dfsGraph(g, 0, dfsOut);

        std::cout << "Test 1 | Input: Undirected graph V=5, E=7\n";
        std::cout << "Output: BFS=";
        printArr(bfsOut, bfsLen);
        std::cout << ", DFS=";
        printArr(dfsOut, dfsLen);
        std::cout << "\nExpected: BFS=[0, 1, 4, 2, 3], DFS=[0, 1, 2, 3, 4]\n\n";

        int expBfs[5] = {0, 1, 4, 2, 3};
        int expDfs[5] = {0, 1, 2, 3, 4};
        assert(bfsLen == 5 && dfsLen == 5);
        for (int i = 0; i < 5; ++i) {
            assert(bfsOut[i] == expBfs[i]);
            assert(dfsOut[i] == expDfs[i]);
        }
        assert(hasEdge(g, 4, 0) == 1);
        destroyGraph(g);
    }

    // Test 2: Do thi co huong co trong so & thao tac xoa canh
    {
        struct Graph* g = createGraph(4, 1);
        addEdge(g, 0, 1, 4);
        addEdge(g, 0, 2, 8);
        addEdge(g, 1, 3, 6);
        addEdge(g, 2, 3, -2);

        assert(hasEdge(g, 2, 3) == 1 && getEdgeWeight(g, 2, 3) == -2);
        assert(hasEdge(g, 3, 2) == 0);

        int removed = removeEdge(g, 0, 1);
        int bfsOut[4];
        int bfsLen = bfsGraph(g, 0, bfsOut);

        std::cout << "Test 2 | Input: Directed weighted graph V=4, removeEdge(0,1)\n";
        std::cout << "Output: removed=" << removed << ", BFS=";
        printArr(bfsOut, bfsLen);
        std::cout << "\nExpected: removed=1, BFS=[0, 2, 3]\n\n";

        assert(removed == 1);
        assert(hasEdge(g, 0, 1) == 0);
        int expBfs[3] = {0, 2, 3};
        assert(bfsLen == 3);
        for (int i = 0; i < 3; ++i) {
            assert(bfsOut[i] == expBfs[i]);
        }
        destroyGraph(g);
    }

    // Test 3: Truong hop bien - do thi 1 dinh va do thi rong V=0
    {
        struct Graph* g1 = createGraph(1, 0);
        int out1[1];
        int len1 = bfsGraph(g1, 0, out1);
        std::cout << "Test 3a | Input: Single vertex V=1\n";
        std::cout << "Output: BFS=";
        printArr(out1, len1);
        std::cout << " | Expected: [0]\n";
        assert(len1 == 1 && out1[0] == 0);
        destroyGraph(g1);

        struct Graph* g0 = createGraph(0, 1);
        int len0 = bfsGraph(g0, 0, out1);
        std::cout << "Test 3b | Input: Empty graph V=0\n";
        std::cout << "Output: len=" << len0 << " | Expected: len=0\n\n";
        assert(len0 == 0);
        destroyGraph(g0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
