#ifndef IFT_ALGORITHM_HPP
#define IFT_ALGORITHM_HPP

#include "SegmentationAlgorithm.hpp"
#include "Graph.hpp"

#include <opencv2/opencv.hpp>
#include <vector>
#include <queue>
#include <unordered_map>

struct IFTQueueNode {
    int vertex;
    double cost;

    IFTQueueNode(int vertex, double cost);
};

struct CompareIFTQueueNode {
    bool operator()(const IFTQueueNode &a, const IFTQueueNode &b);
};

class IFTAlgorithm : public SegmentationAlgorithm {
private:
    std::unordered_map<int, int> seeds;

    std::vector<double> cost;
    std::vector<int> label;
    std::vector<int> predecessor;

    std::priority_queue<
        IFTQueueNode,
        std::vector<IFTQueueNode>,
        CompareIFTQueueNode>
        priorityQueue;

public:
    IFTAlgorithm(int width, int height);

    void preProcessor() override;
    void processor() override;
    cv::Mat posProcessor() override;
};

#endif