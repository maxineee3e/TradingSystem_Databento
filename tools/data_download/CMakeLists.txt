# 这个文件是必须的，否则 add_subdirectory 会报你看到的错
add_executable(download_equities
    download_equities.cpp
)

# 让它能找到 include/databento/*.hpp
target_include_directories(download_equities PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)
