#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a single edge in the graph
struct Edge {
    int src;    
    int dest;   
    int weight; 
};

// Struct to represent the graph itself
struct Graph {
    int V;      
    int E;      
    struct Edge* edge; 
};

// Struct to represent a subset for Union-Find (DSU)
struct subset {
    int parent;
    int rank; 
};

// --- DSU (Union-Find) Helper Functions ---
// Finds the representative (root) of the set that element 'i' belongs to.
int find(struct subset subsets[], int i) {
    if (subsets[i].parent != i) {
        subsets[i].parent = find(subsets, subsets[i].parent);
    }
    return subsets[i].parent;
}

// Union function with Union by Rank optimization
void Union(struct subset subsets[], int xroot, int yroot) {
    // Attach the smaller rank tree under the root of the high rank tree.
    if (subsets[xroot].rank < subsets[yroot].rank) {
        subsets[xroot].parent = yroot;
    } else if (subsets[xroot].rank > subsets[yroot].rank) {
        subsets[yroot].parent = xroot;
    } else {
        // If ranks are the same, make one as root and increment its rank.
        subsets[yroot].parent = xroot;
        subsets[xroot].rank++;
    }
}

int compareEdges(const void* a, const void* b) {
    struct Edge* a_edge = (struct Edge*)a;
    struct Edge* b_edge = (struct Edge*)b;
    return a_edge->weight - b_edge->weight;
}

// --- Main Kruskal's Algorithm Function ---
void KruskalMST(struct Graph* graph) {
    int V = graph->V;
    int E = graph->E;
    
    // 1. Allocate memory for the final MST (will have V-1 edges)
    struct Edge* mstResult = (struct Edge*)malloc((V - 1) * sizeof(struct Edge));
    int mstEdgeCount = 0;
    int i = 0; 

    // 2. Sort all edges in non-decreasing order of their weight
    qsort(graph->edge, E, sizeof(struct Edge), compareEdges);

    // 3. Allocate memory for DSU subsets
    struct subset* subsets = (struct subset*)malloc(V * sizeof(struct subset));
    // 4. Initialize DSU: Create V subsets, one for each vertex
    for (int v = 0; v < V; ++v) {
        subsets[v].parent = v; 
        subsets[v].rank = 0;  
    }

    printf("Following are the edges in the constructed MST:\n");
    int totalWeight = 0;

    // 5. Iterate through sorted edges until MST has V-1 edges
    while (mstEdgeCount < V - 1 && i < E) {
        struct Edge next_edge = graph->edge[i++];

        // 6. Find the roots of the two vertices of this edge
        int x = find(subsets, next_edge.src);
        int y = find(subsets, next_edge.dest);

        if (x != y) {
            mstResult[mstEdgeCount++] = next_edge;            
            Union(subsets, x, y);
        }
    }

    // 8. Print the resulting MST
    for (i = 0; i < mstEdgeCount; ++i) {
        printf("%d -- %d == %d\n", mstResult[i].src, mstResult[i].dest, mstResult[i].weight);
        totalWeight += mstResult[i].weight;
    }
    printf("Total Weight of MST: %d\n", totalWeight);
    free(mstResult);
    free(subsets);
}

struct Graph* createGraph(int V, int E) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->E = E;
    graph->edge = (struct Edge*)malloc(E * sizeof(struct Edge));
    return graph;
}

int main() {
    int V = 4; // 4 vertices (0=A, 1=B, 2=C, 3=D)
    int E = 6; // 6 edges
    struct Graph* graph = createGraph(V, E);

    graph->edge[0].src = 0;
    graph->edge[0].dest = 1;
    graph->edge[0].weight = 1;

    graph->edge[1].src = 2;
    graph->edge[1].dest = 3;
    graph->edge[1].weight = 2;

    graph->edge[2].src = 0;
    graph->edge[2].dest = 2;
    graph->edge[2].weight = 3;

    graph->edge[3].src = 1;
    graph->edge[3].dest = 2;
    graph->edge[3].weight = 4;

    graph->edge[4].src = 1;
    graph->edge[4].dest = 3;
    graph->edge[4].weight = 5;

    graph->edge[5].src = 0;
    graph->edge[5].dest = 3;
    graph->edge[5].weight = 6;

    // Run Kruskal's algorithm
    KruskalMST(graph);

    free(graph->edge);
    free(graph);

    return 0;
}