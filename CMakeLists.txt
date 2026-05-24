cmake_minimum_required(VERSION 3.14)
project(fitness_tracker_lab3 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(userver COMPONENTS core postgresql REQUIRED)

add_executable(fitness-api
    src/main.cpp
    src/auth/session_service.cpp
    src/components/fitness_component.cpp
    src/dto/json.cpp
    src/handlers/api_handlers.cpp
    src/repositories/in_memory_repository.cpp
    src/repositories/postgres_repository.cpp
    src/services/fitness_service.cpp
    src/utils/http.cpp
)

target_include_directories(fitness-api PRIVATE src)
target_compile_definitions(fitness-api PRIVATE FITNESS_WITH_POSTGRES=1)
target_link_libraries(fitness-api PRIVATE userver::core userver::postgresql)
