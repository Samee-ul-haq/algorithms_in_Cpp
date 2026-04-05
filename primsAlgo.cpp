#include <iostream>
#include <climits>
using namespace std;

int findMinVertex(int* weight, bool* visited, int n) {
    int minVertex = -1;
    for (int i = 0; i < n; i++) {
        if (!visited[i] && (minVertex == -1 || weight[i] < weight[minVertex])) {
            minVertex = i;
        }
    }
    return minVertex;
}

void prims(int** edges, int n) {
    bool* visited = new bool[n];
    int* parent = new int[n];
    int* weight = new int[n];

    for (int i = 0; i < n; i++) {
        visited[i] = false;
        weight[i] = INT_MAX;
    }

    parent[0] = -1;
    weight[0] = 0;

    for (int i = 0; i < n - 1; i++) {
        int minVertex = findMinVertex(weight, visited, n);
        visited[minVertex] = true;

        for (int j = 0; j < n; j++) {
            if (edges[minVertex][j] != 0 && !visited[j]) {
                if (edges[minVertex][j] < weight[j]) {
                    weight[j] = edges[minVertex][j];
                    parent[j] = minVertex;
                }
            }
        }
    }

    cout << "Edge  Weight\n";
    for (int i = 1; i < n; i++) {
        cout << parent[i] << " - " << i << "  " << weight[i] << endl;
    }
}

int main() {
    int n = 5;
    int** edges = new int*[n];
    for (int i = 0; i < n; i++) {
        edges[i] = new int[n];
        for (int j = 0; j < n; j++)
            edges[i][j] = 0;
    }

    // Graph (Adjacency Matrix)
    edges[0][1] = 2; edges[1][0] = 2;
    edges[0][3] = 6; edges[3][0] = 6;
    edges[1][2] = 3; edges[2][1] = 3;
    edges[1][3] = 8; edges[3][1] = 8;
    edges[1][4] = 5; edges[4][1] = 5;
    edges[2][4] = 7; edges[4][2] = 7;
    edges[3][4] = 9; edges[4][3] = 9;

    prims(edges, n);

    return 0;
}