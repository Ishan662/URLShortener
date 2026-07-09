cmake_minimum_required(VERSION 3.20)

project(URLShortener)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Crow CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)


add_executable(
    URLShortener
    src/main.cpp
)


target_link_libraries(
    URLShortener
    PRIVATE
    Crow::Crow
    nlohmann_json::nlohmann_json
)