#ifndef UNION_FIND_HPP
#define UNION_FIND_HPP

#include<vector>

class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    UnionFind(int n);

    int find(int i);

    void unite(int i, int j);
};

#endif