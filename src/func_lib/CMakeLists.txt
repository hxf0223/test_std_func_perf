cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME func_lib)
project(${PROJECT_NAME}
    LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

set(SRCS std_func.cc)
set(HEADERS std_func.h)

add_library(${PROJECT_NAME} SHARED
    ${SRCS}
)

# 设置库的属性
set_target_properties(${PROJECT_NAME} PROPERTIES
    VERSION 1.0.0
    SOVERSION 1
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}
    pthread
)

install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION lib
)

install(FILES ${HEADERS}
    DESTINATION include/${PROJECT_NAME}
)