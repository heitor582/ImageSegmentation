#ifndef COUSTY_HIERARCHY_HPP
#define COUSTY_HIERARCHY_HPP

#include "SegmentationAlgorithm.hpp"
#include <opencv2/opencv.hpp>
#include <vector>

class CoustyHierarchyAlgorithm : public SegmentationAlgorithm{
private:
    std::vector<double> thresholds;
    std::vector<int> finalLabels;

public:
    CoustyHierarchyAlgorithm(const std::vector<double> &thresholds);

    void preProcessor() override;
    void processor() override;
    cv::Mat posProcessor() override;
};

#endif