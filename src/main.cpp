#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

#include "Graph.hpp"
#include "ImageGraphBuilder.hpp"
#include "Felzenszwalb.hpp"
#include "CoustyHierarchy.hpp"
#include "IFT.hpp"
#include "Visualization.hpp"

std::string chooseImage()
{
    int option = 0;
    while (option == 0)
    {
        std::cout << "Choose an image:\n";
        std::cout << "1 - ColorImage\n";
        std::cout << "2 - GrayImage\n";
        std::cout << "3 - Black Cat\n";
        std::cout << "4 - Exit\n";
        std::cout << "Option: ";

        std::cin >> option;

        if (option == 1)
        {
            return "../imgs/input/color.png";
        }
        else if (option == 2)
        {
            return "../imgs/input/gray.png";
        }
        else if (option == 3)
        {
            return "../imgs/input/chokito.png";
        }
        else if (option == 4)
        {
            std::exit(0);
        }
        else
        {
            option = 0;
        }
    }

    return "../imgs/input/chokito.png";
}

int chooseAlgorithm()
{
    int option = 0;
    while (option == 0)
    {
        std::cout << "\nChoose an algorithm:\n";
        std::cout << "1 - Felzenszwalb-Huttenlocher\n";
        std::cout << "2 - Cousty Hierarchical MST\n";
        std::cout << "3 - IFT Image Foresting Transform\n";
        std::cout << "4 - Exit\n";
        std::cout << "Option: ";

        std::cin >> option;
        if (option == 4)
        {
            std::exit(0);
        }
        else if (option > 4 || option < 1)
        {
            option = 0;
        }
    }

    return option;
}

double chooseThresholds()
{
    std::cout << "\nChoose a threshold !!\n";
    std::cout << "1 - 2.5\n";
    std::cout << "2 - 3.5\n";
    std::cout << "3 - 4.5\n";

    int option;
    std::cin >> option;

    if (option == 1)
        return 2.5;
    if (option == 2)
        return 3.5;
    if (option == 3)
        return 4.5;
    return 5.0;
}

Graph createGraph(cv::Mat image)
{
    Graph graph = ImageGraphBuilder::connect8(image);

    std::cout << "Graph created.\n";
    std::cout << "Vertices: " << graph.getNumberOfVertices() << "\n";
    std::cout << "Edges: " << graph.getEdges().size() << "\n";
    return graph;
}

int main()
{
    int count = 0;
    while (true)
    {
        std::string imagePath = chooseImage();

        cv::Mat image;

        if (imagePath == "../imgs/input/gray.png")
        {
            image = cv::imread(imagePath, cv::IMREAD_GRAYSCALE);
        }
        else
        {
            image = cv::imread(imagePath, cv::IMREAD_COLOR);
        }

        if (image.empty())
        {
            std::cout << "Could not open image: " << imagePath << "\n";
            return 1;
        }

        std::cout << "Image loaded successfully.\n";

        int algorithmOption = chooseAlgorithm();

        cv::Mat labels;

        if (algorithmOption == 1)
        {
            double sigma;
            std::cout << "Enter sigma value for Gaussian blur (e.g., 0.8): ";
            std::cin >> sigma;

            cv::Mat kernel = (cv::Mat_<float>(3, 3) << 0, -1, 0, -1, 5, -1, 0, -1, 0);

            cv::Mat blurred;
            cv::GaussianBlur(image, blurred, cv::Size(0, 0), sigma);

            cv::Mat convolved;
            cv::filter2D(blurred, convolved, -1, kernel);

            Graph graph = createGraph(convolved);

            FelzenszwalbAlgorithm algorithm(300.0, 20);
            labels = algorithm.run(graph);
        }
        else if (algorithmOption == 2)
        {
            Graph graph = createGraph(image);
            double value = chooseThresholds();
            std::vector<double> thresholds = {value};

            CoustyHierarchyAlgorithm algorithm(thresholds);
            labels = algorithm.run(graph);
        }
        else if (algorithmOption == 3)
        {
            Graph graph = createGraph(image);
            int width = graph.getWidth();
            int height = graph.getHeight();

            IFTAlgorithm algorithm(width, height);
            labels = algorithm.run(graph);
        }

        cv::Mat output = labelsToRandomColors(labels);
        std::string outputPath =
            "../imgs/output/output_algorithmOption." +
            std::to_string(algorithmOption) +
            "_run." +
            std::to_string(count) +
            ".png";

        cv::imshow("Segmentation Result", output);
        cv::imwrite(outputPath, output);

        std::cout << "Output saved as " << outputPath << "\n";
        cv::waitKey(5000);

        int option = 1;

        std::cout << "\nTry again:\n";
        std::cout << "1 - Yes\n";
        std::cout << "Any Key - No\n";
        std::cout << "Option: ";

        std::cin >> option;
        if (option != 1)
        {
            return 0;
        }
        count++;
    }

    return 0;
}