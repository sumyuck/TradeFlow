cmake_minimum_required(VERSION 3.10)
project(StockOrderBook)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compiler flags
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")
endif()

# Include directories
include_directories(src)

# Source files
set(SOURCES
    src/order.cpp
    src/fibonacci_heap.cpp
    src/red_black_tree.cpp
    src/order_book.cpp
    src/main.cpp
)

# Create executable
add_executable(orderbook ${SOURCES})

# Test executable
add_executable(test_orderbook tests/test_order_book.cpp ${SOURCES})

# Set output directories
set_target_properties(orderbook PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

set_target_properties(test_orderbook PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
