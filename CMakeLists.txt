cmake_minimum_required(VERSION 3.20)
project(ElectronicsStoreManagementSystem CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Electronics Store Management System")
file(GLOB HEADERS CONFIGURE_DEPENDS "${SRC_DIR}/*.hpp")

add_executable(ElectronicsStore
    "${SRC_DIR}/Electronics Store Management System.cpp"
    ${HEADERS}
)
target_include_directories(ElectronicsStore PRIVATE "${SRC_DIR}")
