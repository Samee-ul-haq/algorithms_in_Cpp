#include <iostream>
#include<vector>
using namespace std;

class DSU {
    vector<int> parent, size;
public:
    DSU(int n) {
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // Path compression
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry) return;
        if (size[rx] < size[ry]) swap(rx, ry);
        parent[ry] = rx;
        size[rx] += size[ry];
    }

    bool sameSet(int x, int y) {
        return find(x) == find(y);
    }
};

// Maintain a partition of elements into disjoint sets.

// Two main operations:

// Find(x): Find representative (parent) of the set containing x.

// Union(x, y): Merge sets containing x and y.

// 2. Optimizations

// Path Compression in find() → flattens the tree.

// Union by Rank/Size → attach smaller tree under larger one.

// Both make operations almost O(α(n)) ≈ constant time.

// 3. Common Use Cases

// Connected components in graphs.

// Cycle detection in undirected graphs.

// Kruskal’s MST algorithm.

// Dynamic connectivity problems.