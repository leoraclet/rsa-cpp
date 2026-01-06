cmake_minimum_required(VERSION 3.23)
project(rsa_cpp)

set(CMAKE_CXX_STANDARD 14)

add_executable(rsa_cpp src/main.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE gmp)

# See https://blog.kotatsu.dev/posts/2024-04-10-nixpkgs-clangd-missing-headers/
# Not sure if it works, but hey, it doesn't hurt
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES})
    set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES ${CMAKE_C_IMPLICIT_INCLUDE_DIRECTORIES})
endif()
