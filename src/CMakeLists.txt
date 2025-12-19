add_subdirectory(func_lib)

find_package(benchmark REQUIRED)

set(SRCS main.cc)

add_executable(benchmark_app
    ${SRCS}
)

target_link_libraries(benchmark_app
    func_lib
    benchmark::benchmark
    pthread
)