#ifndef FELZENSZWALB_HPP
#define FELZENSZWALB_HPP

#include "SegmentationAlgorithm.hpp"
#include <opencv2/opencv.hpp>
#include <vector>

class FelzenszwalbAlgorithm : public SegmentationAlgorithm{
private:
    double k;
    int minSize;
    std::vector<int> finalLabels;

public:
    FelzenszwalbAlgorithm(double k, int minSize);

    void preProcessor() override;
    void processor() override;
    cv::Mat posProcessor() override;
};

#endif