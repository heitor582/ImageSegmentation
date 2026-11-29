#include "ImageGraphBuilder.hpp"
#include "Visualization.hpp"
#include <cmath>
#include <stdexcept>
#include <vector>
#include <utility>
#include <unordered_map>
#include <random>


double ImageGraphBuilder::colorDistance(const cv::Mat &image, int x1, int y1, int x2, int y2){
    cv::Vec3b c1 = image.at<cv::Vec3b>(y1, x1);
    cv::Vec3b c2 = image.at<cv::Vec3b>(y2, x2);

    double db = (double)(c1[0]) - (double)(c2[0]);
    double dg = (double)(c1[1]) - (double)(c2[1]);
    double dr = (double)(c1[2]) - (double)(c2[2]);

    return std::sqrt(db * db + dg * dg + dr * dr);
}

double ImageGraphBuilder::grayDistance(const cv::Mat &image, int x1, int y1, int x2, int y2){
    uchar p1 = image.at<uchar>(y1, x1);
    uchar p2 = image.at<uchar>(y2, x2);

    return std::abs((int)(p1) - (int)(p2));
}

double ImageGraphBuilder::pixelDistance(const cv::Mat &image, int x1, int y1, int x2, int y2){
    if (image.channels() == 1){
        return grayDistance(image, x1, y1, x2, y2);
    }
    if (image.channels() == 3){
        return colorDistance(image, x1, y1, x2, y2);
    }
    throw std::runtime_error("Unsupported image format.");
}

Graph ImageGraphBuilder::connect8(const cv::Mat &image){
    if (image.empty()){
        throw std::runtime_error("Image is empty.");
    }

    int width = image.cols;
    int height = image.rows;
    Graph graph(width, height);

    std::vector<std::pair<int, int>> directions = {
        {1, 0}, {0, 1}, {1, 1}, {-1, 1}
    };

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            int source = Graph::pixelId(x, y, width);

            for (auto [dx, dy] : directions){
                int nx = x + dx;
                int ny = y + dy;

                if (nx >= 0 && nx < width && ny >= 0 && ny < height){
                    int target = Graph::pixelId(nx, ny, width);
                    double weight = pixelDistance(image, x, y, nx, ny);

                    graph.addUndirectedEdge(source, target, weight);
                }
            }
        }
    }
    return graph;
}



cv::Mat labelsToRandomColors(const cv::Mat &labels){
    cv::Mat output(labels.rows, labels.cols, CV_8UC3);
    std::unordered_map<int, cv::Vec3b> colorMap;
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> colorValue(0, 255);

    for (int y = 0; y < labels.rows; y++){
        for (int x = 0; x < labels.cols; x++){
            int label = labels.at<int>(y, x);

            if (colorMap.find(label) == colorMap.end()){
                uchar blue = (uchar)(colorValue(rng));
                uchar green = (uchar)(colorValue(rng));
                uchar red = (uchar)(colorValue(rng));
                colorMap[label] = cv::Vec3b(blue, green, red);
            }
            output.at<cv::Vec3b>(y, x) = colorMap[label];
        }
    }
    return output;
}