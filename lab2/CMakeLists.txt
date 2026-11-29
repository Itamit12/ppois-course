cmake_minimum_required(VERSION 3.15)
project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Domain model library ===
add_library(lab2_lib
    src/Common.cpp
    src/People.cpp
    src/Fleet.cpp
    src/Operations.cpp
    src/Commerce.cpp
    src/Services.cpp
    src/Management.cpp
)
target_include_directories(lab2_lib PUBLIC include)

# === Demo CLI ===
add_executable(lab2_cli src/demo.cpp)
target_link_libraries(lab2_cli PRIVATE lab2_lib)
