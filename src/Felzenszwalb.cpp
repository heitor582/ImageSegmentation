#include "Felzenszwalb.hpp"
#include "UnionFind.hpp"
#include <algorithm>
#include <vector>

FelzenszwalbAlgorithm::FelzenszwalbAlgorithm(double k, int minSize): k(k), minSize(minSize){
}

void FelzenszwalbAlgorithm::preProcessor(){
    if (graph) {
        finalLabels.assign(graph->getNumberOfVertices(), 0);
    }
}

void FelzenszwalbAlgorithm::processor(){
    if (!graph) return;

    int numVertices = graph->getNumberOfVertices();
    std::vector<Edge> edges = graph->getEdges();

    // Ordenação das arestas do menor para o maior peso
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.weight < b.weight;
    });

    UnionFind dsu(numVertices);
    
    // Controle paralelo de tamanho e diferença interna
    // (evitando struct original engessada do Universe)
    std::vector<double> intDiff(numVertices, 0.0);
    std::vector<int> compSize(numVertices, 1);

    // Passo 1: Construir as regiões de acordo com o critério Int + k/|C|
    for (const auto &edge : edges) {
        int root_a = dsu.find(edge.source);
        int root_b = dsu.find(edge.target);

        if (root_a != root_b) {
            double tau_a = k / compSize[root_a];
            double tau_b = k / compSize[root_b];
            
            double mint = std::min(intDiff[root_a] + tau_a, intDiff[root_b] + tau_b);

            if (edge.weight <= mint) {
                int mergedSize = compSize[root_a] + compSize[root_b];
                
                dsu.unite(root_a, root_b);
                int new_root = dsu.find(root_a);
                
                intDiff[new_root] = edge.weight;
                compSize[new_root] = mergedSize;
            }
        }
    }

    // 2 - juntando componentes menores que o minSize (o artigo exige)
    for (const auto &edge : edges) {
        int root_a = dsu.find(edge.source);
        int root_b = dsu.find(edge.target);

        if (root_a != root_b) {
            if (compSize[root_a] < minSize || compSize[root_b] < minSize) {
                int mergedSize = compSize[root_a] + compSize[root_b];
                
                dsu.unite(root_a, root_b);
                int new_root = dsu.find(root_a);
                
                compSize[new_root] = mergedSize;
            }
        }
    }

    // coloca ID final de cada vértice baseado na raiz oficial do componente
    for (int i = 0; i < numVertices; ++i) {
        finalLabels[i] = dsu.find(i);
    }
}

cv::Mat FelzenszwalbAlgorithm::posProcessor(){
    if (!graph) return cv::Mat();

    int width = graph->getWidth();
    int height = graph->getHeight();
    cv::Mat labels(height, width, CV_32S);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int id = Graph::pixelId(x, y, width);
            labels.at<int>(y, x) = finalLabels[id];
        }
    }

    return labels;
}