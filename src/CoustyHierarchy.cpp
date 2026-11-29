#include "CoustyHierarchy.hpp"
#include <algorithm>
#include <numeric>
#include "UnionFind.hpp"

CoustyHierarchyAlgorithm::CoustyHierarchyAlgorithm(const std::vector<double> &thresholds): thresholds(thresholds){
}

void CoustyHierarchyAlgorithm::preProcessor(){
    if (graph) {
        finalLabels.assign(graph->getNumberOfVertices(), 0);
    }
}

void CoustyHierarchyAlgorithm::processor(){
    if (!graph) return;

    std::vector<Edge> edges = graph->getEdges();

    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.weight < b.weight;
    });

    int numVertices = graph->getNumberOfVertices();
    UnionFind dsu(numVertices);

    double max_alpha = thresholds.empty() ? 0.0 : thresholds.back();

    for (const auto &edge : edges) {
        if (edge.weight <= max_alpha) {
            dsu.unite(edge.source, edge.target);
        } else {
            break; 
        }
    }

    for (int i = 0; i < numVertices; ++i) {
        finalLabels[i] = dsu.find(i);
    }
}

cv::Mat CoustyHierarchyAlgorithm::posProcessor(){
    int width = graph->getWidth();
    int height = graph->getHeight();
    
    cv::Mat outLabels(height, width, CV_32S);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int vertexId = Graph::pixelId(x, y, width);
            outLabels.at<int>(y, x) = finalLabels[vertexId];
        }
    }

    return outLabels;
}