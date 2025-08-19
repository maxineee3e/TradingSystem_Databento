cmake_minimum_required(VERSION 3.24)
project(databento_historical_example CXX)
include(FetchContent)

# 拉取 databento C++ SDK
FetchContent_Declare(
  databento
  GIT_REPOSITORY https://github.com/databento/databento-cpp.git
  GIT_TAG HEAD
)
FetchContent_MakeAvailable(databento)

add_executable(example main.cpp)
target_link_libraries(example PRIVATE databento::databento)
