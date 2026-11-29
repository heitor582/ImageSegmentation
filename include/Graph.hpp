#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <unordered_map>

struct Edge {
    int source;
    int target;
    double weight;

    Edge(int source, int target, double weight);
};

class Graph {
private:
    int width;
    int height;

    std::unordered_map<int, std::vector<Edge>> adjacencyList;
    std::vector<Edge> edges;

public:
    Graph(int width, int height);

    void addUndirectedEdge(int source, int target, double weight);

    const std::unordered_map<int, std::vector<Edge>>& getAdjacencyList() const;
    const std::vector<Edge>& getEdges() const;

    int getWidth() const;
    int getHeight() const;
    int getNumberOfVertices() const;

    static int pixelId(int x, int y, int width);
};

#endif