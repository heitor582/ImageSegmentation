#include "Graph.hpp"

Edge::Edge(int source, int target, double weight) : source(source), target(target), weight(weight){
}

Graph::Graph(int width, int height): width(width), height(height) {
}

void Graph::addUndirectedEdge(int source, int target, double weight) {
    Edge edge(source, target, weight);
    Edge reverse(target, source, weight);

    adjacencyList[source].push_back(edge);
    adjacencyList[target].push_back(reverse); 
    edges.push_back(edge);
}

const std::unordered_map<int, std::vector<Edge>>& Graph::getAdjacencyList() const {
    return adjacencyList;
}

const std::vector<Edge>& Graph::getEdges() const {
    return edges;
}

int Graph::getWidth() const {
    return width;
}

int Graph::getHeight() const {
    return height;
}

int Graph::getNumberOfVertices() const {
    return width * height;
}

int Graph::pixelId(int x, int y, int width) {
    return y * width + x;
}