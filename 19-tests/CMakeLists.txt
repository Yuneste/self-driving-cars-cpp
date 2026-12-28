cmake_minimum_required(VERSION 3.28)
project(cars LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(-Wall -Wextra)

find_package(raylib CONFIG REQUIRED)
find_package(Catch2 CONFIG REQUIRED)

add_library(cars track.cpp car.cpp training.cpp)
target_link_libraries(cars PUBLIC raylib)

add_executable(train train.cpp)
target_link_libraries(train PRIVATE cars)

add_executable(watch watch.cpp)
target_link_libraries(watch PRIVATE cars)

add_executable(exam exam.cpp)
target_link_libraries(exam PRIVATE cars)

add_executable(tests car_test.cpp)
target_link_libraries(tests PRIVATE cars Catch2::Catch2WithMain)
