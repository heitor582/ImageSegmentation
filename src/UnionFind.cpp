#include "UnionFind.hpp"
#include <numeric>


UnionFind::UnionFind(int n) {
    parent.resize(n);
    rank.resize(n, 0);
    std::iota(parent.begin(), parent.end(), 0);
}

int UnionFind::find(int i) {
    if (parent[i] == i)
        return i;
    return parent[i] = find(parent[i]); 
}

void UnionFind::unite(int i, int j) {
    int root_i = find(i);
    int root_j = find(j);

    if (root_i != root_j) {
        if (rank[root_i] < rank[root_j]) {
            parent[root_i] = root_j;
        } else if (rank[root_i] > rank[root_j]) {
            parent[root_j] = root_i;
        } else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
    }
}
