#include <iostream>
#include "KMeansSegmenter.h"

int main() {
    const int K = 10;
    const int ITERATIONS = 10;
    const std::string INPUT_PATH = "assets/cat.jpg";
    const std::string OUTPUT_PATH = "results/cat_segmented.jpg";

    try {
        KMeansSegmenter segmenter(K, INPUT_PATH);

        segmenter.run(ITERATIONS);

        segmenter.saveImage(OUTPUT_PATH);

    } catch (const std::exception& e) {
        std::cerr << "An unexpected exception occurred: " << e.what() << std::endl;

        return -1;
    }

    return 0;
}
