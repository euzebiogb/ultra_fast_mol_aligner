cmake_minimum_required(VERSION 3.10)
project(SuperAligner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Otimização extrema para GCC
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -DNDEBUG -ffast-math")

# OpenMP
find_package(OpenMP REQUIRED)
if(OpenMP_CXX_FOUND)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

# Eigen3
find_package(Eigen3 3.3 REQUIRED NO_MODULE)
if(EIGEN3_FOUND)
    include_directories(${EIGEN3_INCLUDE_DIR})
endif()

# Incluir headers
include_directories(src)

# Arquivos fonte
file(GLOB_RECURSE SRC_FILES "src/*.cpp")

# Executável
add_executable(super_aligner ${SRC_FILES})
target_link_libraries(super_aligner Eigen3::Eigen)
if(OpenMP_CXX_FOUND)
    target_link_libraries(super_aligner OpenMP::OpenMP_CXX)
endif()
