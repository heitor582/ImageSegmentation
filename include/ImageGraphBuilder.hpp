#ifndef IMAGE_GRAPH_BUILDER_HPP
#define IMAGE_GRAPH_BUILDER_HPP

#include "Graph.hpp"
#include <opencv2/opencv.hpp>

class ImageGraphBuilder {
private:
    static double colorDistance(const cv::Mat &image, int x1, int y1, int x2, int y2);
    static double grayDistance(const cv::Mat &image, int x1, int y1, int x2, int y2);
    static double pixelDistance(const cv::Mat &image, int x1, int y1, int x2, int y2);

public:
    static Graph connect8(const cv::Mat &image);
};

#endif