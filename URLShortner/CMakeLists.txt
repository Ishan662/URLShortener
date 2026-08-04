cmake_minimum_required(VERSION 3.20)

project(URLShortener)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Crow CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)


add_executable(
    URLShortener
    src/main.cpp
    src/database/Database.cpp
    src/models/Url.cpp
    src/repositories/UrlRepository.cpp
    src/services/UrlService.cpp
    src/utils/ShortCodeGenerator.cpp
    src/utils/UrlValidator.cpp
    src/controllers/UrlController.cpp
)

target_include_directories(URLShortener PRIVATE src)

target_link_libraries(
    URLShortener
    PRIVATE
    Crow::Crow
    nlohmann_json::nlohmann_json
    SQLite::SQLite3
)