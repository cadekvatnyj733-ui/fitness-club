cmake_minimum_required(VERSION 3.16)
project(FitnessClubServer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(fitness_domain
    src/membership.cpp
)
target_include_directories(fitness_domain PUBLIC include)

add_executable(fitness_server
    src/main.cpp
)
target_link_libraries(fitness_server PRIVATE fitness_domain)

if(MSVC)
    target_compile_options(fitness_domain PRIVATE /W4 /permissive-)
    target_compile_options(fitness_server PRIVATE /W4 /permissive-)
else()
    target_compile_options(fitness_domain PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(fitness_server PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_executable(membership_tests tests/membership_tests.cpp)
target_link_libraries(membership_tests PRIVATE fitness_domain)
add_test(NAME membership_tests COMMAND membership_tests)

add_executable(repository_tests tests/repository_tests.cpp)
target_link_libraries(repository_tests PRIVATE fitness_domain)
add_test(NAME repository_tests COMMAND repository_tests)
