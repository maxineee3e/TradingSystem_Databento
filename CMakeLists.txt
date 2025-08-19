cmake_minimum_required(VERSION 3.16)
project(TradingSystem_Databento CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 关键：导出编译数据库，供 VSCode 解析
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(tools/data_download)

include_directories(/path/to/databento-sdk/include)
include_directories(${CMAKE_SOURCE_DIR}/include)

# 关键：把项目里的 include 目录加到这个目标
target_include_directories(download_equities PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# databento SDK 子项目（你已将源码放在 ./databento）
add_subdirectory(databento)

# 识别导出的库目标名
set(DB_LIB "")
if (TARGET databento)
  set(DB_LIB databento)
elseif (TARGET databento::databento)
  set(DB_LIB databento::databento)
elseif (TARGET Databento::databento)
  set(DB_LIB Databento::databento)
else()
  message(FATAL_ERROR "Could not find databento library target after add_subdirectory(databento).")
endif()

# 源码
file(GLOB SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_library(trading_core STATIC ${SOURCES})
target_include_directories(trading_core PUBLIC ${CMAKE_SOURCE_DIR}/include)

# 主程序
add_executable(trading_main ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_include_directories(trading_main PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(trading_main PRIVATE trading_core ${DB_LIB})
set_target_properties(trading_main PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# 下载器
target_include_directories(download_equities PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(download_equities PRIVATE ${DB_LIB})
set_target_properties(download_equities PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
