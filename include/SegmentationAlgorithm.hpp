#ifndef SEGMENTATION_ALGO_HPP
#define SEGMENTATION_ALGO_HPP

#include "Graph.hpp"
#include <opencv2/opencv.hpp>

class SegmentationAlgorithm{
protected:
    const Graph *graph = nullptr;

public:
    virtual ~SegmentationAlgorithm() = default;

    cv::Mat run(const Graph &inputGraph){
        this->graph = &inputGraph;
        preProcessor();
        processor();
        return posProcessor();
    }

    virtual void preProcessor() = 0;
    virtual void processor() = 0;
    virtual cv::Mat posProcessor() = 0;
};

#endif