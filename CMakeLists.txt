cmake_minimum_required(VERSION 3.15)
project(cpp_estudoapiclinica)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Drogon local
add_subdirectory(drogon)

# pega todos os .cpp automaticamente
file(GLOB_RECURSE SOURCES
    src/*.cpp
)

# cria executável
add_executable(app
    ${SOURCES}
    main.cpp
)

# inclui headers
target_include_directories(app
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# link com drogon
target_link_libraries(app
    PRIVATE
    drogon
    mysqlcppconn
)