cmake_minimum_required(VERSION 3.10)

project(SegmentacjaKMeans)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

find_package(OpenCV REQUIRED)

add_executable(main
    src/main.cpp
    src/KMeansSegmenter.cpp
)

target_link_libraries(main ${OpenCV_LIBS})
