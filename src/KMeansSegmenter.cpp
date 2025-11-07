#include "KMeansSegmenter.h"

#include <iostream>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <chrono>

#include <opencv2/opencv.hpp>

KMeansSegmenter::KMeansSegmenter(int k_val, const std::string& image_path) : K(k_val) {
    srand(time(NULL));

    loadImage(image_path);

    centroids.resize(K);
    assignments.resize(num_pixels);
    centroid_sums.resize(K);
    centroid_counts.resize(K);

    std::cout << "Initialization complete. K = " << K << ", Pixels = " << num_pixels << std::endl;
}

void KMeansSegmenter::run(int num_iterations) {
    initializeCentroids();

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < num_iterations; ++i) {
        assignmentStep();
        updateStep();
        std::cout << "Iteration " << (i + 1) << "/" << num_iterations << " complete." << std::endl;
    }

    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);

    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "SERIAL TIME (T1): " << duration.count() << " ms" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;
}

void KMeansSegmenter::saveImage(const std::string& output_path) {
    cv::Mat output_image(height, width, CV_8UC3);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int index = y * width + x;

            int cluster_id = assignments[index];

            Color result_color = centroids[cluster_id];

            cv::Vec3b& bgr = output_image.at<cv::Vec3b>(y, x);
            bgr[0] = static_cast<unsigned char>(result_color.r);
            bgr[1] = static_cast<unsigned char>(result_color.g);
            bgr[2] = static_cast<unsigned char>(result_color.b);
        }
    }

    if (!cv::imwrite(output_path, output_image)) {
         std::cerr << "ERROR: Could not save image to: " << output_path << std::endl;
    } else {
         std::cout << "Segmented image saved to: " << output_path << std::endl;
    }
}

void KMeansSegmenter::loadImage(const std::string& path) {
    cv::Mat image = cv::imread(path, cv::IMREAD_COLOR);

    if (image.empty()) {
        std::cerr << "CRITICAL ERROR: Could not load image from: " << path << std::endl;
        exit(1);
    }

    width = image.cols;
    height = image.rows;
    num_pixels = width * height;
    pixels.resize(num_pixels);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            cv::Vec3b bgr = image.at<cv::Vec3b>(y, x);
            int index = y * width + x;
            pixels[index] = {
                static_cast<double>(bgr[0]), // Blue
                static_cast<double>(bgr[1]), // Green
                static_cast<double>(bgr[2])  // Red
            };
        }
    }
}

void KMeansSegmenter::initializeCentroids() {
    for (int k = 0; k < K; ++k) {
        int random_index = rand() % num_pixels;
        centroids[k] = pixels[random_index];
    }
}

void KMeansSegmenter::assignmentStep() {
    for (int i = 0; i < num_pixels; ++i) {
        double min_distance = std::numeric_limits<double>::max();
        int best_cluster = 0;

        for (int k = 0; k < K; ++k) {
            double dist = calculateDistance(pixels[i], centroids[k]);
            if (dist < min_distance) {
                min_distance = dist;
                best_cluster = k;
            }
        }
        assignments[i] = best_cluster;
    }
}

void KMeansSegmenter::updateStep() {
    for (int k = 0; k < K; ++k) {
        centroid_sums[k] = {0, 0, 0};
        centroid_counts[k] = 0;
    }

    for (int i = 0; i < num_pixels; ++i) {
        int k = assignments[i];
        centroid_sums[k] += pixels[i];
        centroid_counts[k]++;
    }

    for (int k = 0; k < K; ++k) {
        if (centroid_counts[k] > 0) {
            centroids[k] = centroid_sums[k] / centroid_counts[k];
        } else {
            centroids[k] = pixels[rand() % num_pixels];
        }
    }
}
