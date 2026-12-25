cmake_minimum_required(VERSION 3.15...3.24)
project(live_quotes LANGUAGES CXX)

include(FetchContent)
find_package(CURL REQUIRED)
FetchContent_Declare(nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    URL_HASH SHA256=42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa)
FetchContent_MakeAvailable(nlohmann_json)

add_library(live_quotes coinbase/live_quotes.cpp)
target_compile_features(live_quotes PUBLIC cxx_std_17)
target_include_directories(live_quotes PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ../src)
target_link_libraries(live_quotes PRIVATE CURL::libcurl nlohmann_json::nlohmann_json)
