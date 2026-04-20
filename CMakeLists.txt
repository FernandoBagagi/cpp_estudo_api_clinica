cmake_minimum_required(VERSION 3.15)
project(cpp_estudoapiclinica)

set(CMAKE_CXX_STANDARD 17)

# inclui headers
include_directories(include)

# pega todos os .cpp automaticamente
file(GLOB_RECURSE SOURCES
    src/*.cpp
)

add_executable(app
    ${SOURCES}
    main.cpp
)

target_link_libraries(app
    mysqlcppconn
)