cmake_minimum_required(VERSION 3.21)
project(SmartLineFactory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
find_package(Threads REQUIRED)
add_compile_options(-Wall -Wextra)

add_library(domain INTERFACE)
target_include_directories(domain INTERFACE src)

add_library(app STATIC src/app/LineService.cpp)
target_link_libraries(app PUBLIC domain Threads::Threads)

add_library(data STATIC
    src/data/BaseDeDonnee.cpp
    src/data/SqliteLineRepository.cpp
    src/data/SqliteMeasurementRepository.cpp)
target_link_libraries(data PUBLIC domain Qt6::Sql)

add_executable(SmartLineFactory src/main.cpp src/ui/MainWindow.cpp)
target_link_libraries(SmartLineFactory PRIVATE app data Qt6::Widgets)

enable_testing()
add_executable(test_lines tests/test_lines.cpp)
target_link_libraries(test_lines PRIVATE app data)
add_test(NAME lines COMMAND test_lines)
add_executable(test_simulation tests/test_simulation.cpp)
target_link_libraries(test_simulation PRIVATE app data)
add_test(NAME simulation COMMAND test_simulation)
