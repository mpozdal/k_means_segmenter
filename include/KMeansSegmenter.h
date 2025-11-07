#pragma once

#include <string>
#include <vector>
#include "Color.h"

class KMeansSegmenter {
public:
    KMeansSegmenter(int k_val, const std::string& image_path);
    void run(int num_iterations);
    void saveImage(const std::string& output_path);

private:
    void loadImage(const std::string& path);
    void initializeCentroids();
    void assignmentStep();
    void updateStep();

    int K;
    int width, height;
    int num_pixels;

    std::vector<Color> pixels;
    std::vector<Color> centroids;
    std::vector<int> assignments;

    std::vector<Color> centroid_sums;
    std::vector<int> centroid_counts;
};
