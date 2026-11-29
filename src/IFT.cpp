#include "IFT.hpp"
#include <limits>
#include <algorithm>
#include <unordered_set>
#include <random>
#include<cmath>
#include<iostream>

IFTQueueNode::IFTQueueNode(int vertex, double cost) : vertex(vertex), cost(cost)
{
}

bool CompareIFTQueueNode::operator()(const IFTQueueNode &a, const IFTQueueNode &b)
{
    return a.cost > b.cost;
}

IFTAlgorithm::IFTAlgorithm(int width, int height)
{
    int n = width * height;
    int maxSeeds = std::max(2, (int)sqrt(n * 0.001));
    maxSeeds = std::clamp(maxSeeds, 2, 20);

    std::mt19937 gen(15);
    std::uniform_int_distribution<int> dist(0, n - 1);

    std::unordered_set<int> used;

    int label = 0;

    while (seeds.size() < maxSeeds)
    {
        int vertexId = dist(gen);

        if (used.find(vertexId) == used.end())
        {
            used.insert(vertexId);

            seeds[vertexId] = label++;
        }
    }

    std::cout<< "Was generated " << maxSeeds << " labels \n";
}

void IFTAlgorithm::preProcessor()
{
    int numberOfVertices = graph->getNumberOfVertices();

    cost.assign(numberOfVertices, std::numeric_limits<double>::infinity());
    label.assign(numberOfVertices, -1);
    predecessor.assign(numberOfVertices, -1);

    while (!priorityQueue.empty())
    {
        priorityQueue.pop();
    }

    for (const auto &seed : seeds)
    {
        int seedVertex = seed.first;
        int seedLabel = seed.second;

        cost[seedVertex] = 0.0;
        label[seedVertex] = seedLabel;
        predecessor[seedVertex] = -1;

        priorityQueue.push(IFTQueueNode(seedVertex, 0.0));
    }
}

void IFTAlgorithm::processor()
{
    const auto &adjacencyList = graph->getAdjacencyList();

    while (!priorityQueue.empty())
    {
        IFTQueueNode current = priorityQueue.top();
        priorityQueue.pop();

        int currentVertex = current.vertex;
        double currentCost = current.cost;

        if (currentCost > cost[currentVertex])
        {
            continue;
        }

        auto it = adjacencyList.find(currentVertex);

        if (it == adjacencyList.end())
        {
            continue;
        }

        for (const Edge &edge : it->second)
        {
            int neighbor = edge.target;
            double newCost = std::max(cost[currentVertex], edge.weight);

            if (newCost < cost[neighbor])
            {
                cost[neighbor] = newCost;
                label[neighbor] = label[currentVertex];
                predecessor[neighbor] = currentVertex;

                priorityQueue.push(IFTQueueNode(neighbor, newCost));
            }
        }
    }
}

cv::Mat IFTAlgorithm::posProcessor()
{
    int width = graph->getWidth();
    int height = graph->getHeight();

    cv::Mat labels(height, width, CV_32S);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int vertex = Graph::pixelId(x, y, width);
            labels.at<int>(y, x) = label[vertex];
        }
    }

    return labels;
}