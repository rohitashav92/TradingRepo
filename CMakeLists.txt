cmake_minimum_required(VERSION 3.15)
project(mini_trading_system LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
add_executable(mini_trading_exe main.cpp)

include(CTest)
enable_testing()

if(BUILD_TESTING)
    add_subdirectory(external/gtest)
    add_subdirectory(quotes)
    add_executable(mini_trading_test 
                    Tests/market_data_test.cpp 
                    Tests/order_test.cpp
                    src/market_data_publisher.hpp)
    target_link_libraries(mini_trading_test gtest_main live_quotes)
    include(GoogleTest)
    gtest_discover_tests(mini_trading_test)
endif()
