cmake_minimum_required(VERSION 3.16)
project(HuffmanCodeAPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Qt6 路径配置
set(CMAKE_PREFIX_PATH "D:/Qt/6.10.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# 源文件
set(SOURCES
    main.cpp
    HuffmanEngine.cpp
    MainWindow.cpp
    TreeViewWidget.cpp
)

set(HEADERS
    HuffmanEngine.h
    MainWindow.h
    TreeViewWidget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
