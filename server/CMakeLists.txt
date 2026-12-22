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

# ЛР7: отдельный REST-сервер. Зависимости загружаются CMake при включении опции.
option(FITNESS_BUILD_HTTP_API "Build REST API server" ON)
if(FITNESS_BUILD_HTTP_API)
    include(FetchContent)
    FetchContent_Declare(httplib
        GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
        GIT_TAG v0.18.3
        GIT_SHALLOW TRUE)
    FetchContent_Declare(json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(httplib json)
    add_executable(fitness_http_server src/http_server.cpp)
    target_link_libraries(fitness_http_server PRIVATE fitness_domain httplib::httplib nlohmann_json::nlohmann_json)
endif()
