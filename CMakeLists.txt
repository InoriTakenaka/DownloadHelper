cmake_minimum_required(VERSION 3.14)
project(DownloadHelper CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch asio (standalone version, header-only)
include(FetchContent)
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/boostorg/asio.git
    GIT_TAG        boost-1.84.0
    GIT_SHALLOW    TRUE
    SOURCE_SUBDIR  asio/include
)
FetchContent_MakeAvailable(asio)

# Find OpenSSL (use system package or vcpkg if available)
find_package(OpenSSL REQUIRED)

# Executable
add_executable(${PROJECT_NAME} src/program.cc)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${OPENSSL_INCLUDE_DIR}
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenSSL::SSL
    OpenSSL::Crypto
)

# Output directories
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   ${CMAKE_SOURCE_DIR}/build/debug
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/build/release
    RUNTIME_OUTPUT_DIRECTORY         ${CMAKE_SOURCE_DIR}/build/$<CONFIG>
)
