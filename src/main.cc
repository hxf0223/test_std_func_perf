#include <algorithm>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include <benchmark/benchmark.h>
#include <cstdint>

#include "func_lib/std_func.h"

namespace {
constexpr std::size_t kElementsSize = 100 * 1024;

std::vector<int32_t> numbers = []() {
  std::mt19937 rng;
  std::uniform_int_distribution dist{-255, 255};

  std::vector<int32_t> numbers(kElementsSize);
  std::generate(begin(numbers), end(numbers), [&]() { return dist(rng); });

  return numbers;
}();

}  // namespace

namespace {

void callStdFunction(benchmark::State& state) {  // Lambda 表达式初始化 std::function，编译内联优化
  std::function<int32_t(int32_t&&, const int32_t&)> adder = [](const int32_t& lhs, const int32_t& rhs) { return lhs + rhs; };

  for (auto _ : state) {
    auto result = std::accumulate(std::begin(numbers), std::end(numbers), 0, adder);
    benchmark::DoNotOptimize(result);
  }
}
BENCHMARK(callStdFunction);

void callStdFunctionPointer(benchmark::State& state) {  // 直接使用函数指针初始化 std::function
  std::function<int32_t(const int32_t&, const int32_t&)> adder(add_std_func_int32);

  for (auto _ : state) {
    auto result = std::accumulate(begin(numbers), end(numbers), 0, adder);
    benchmark::DoNotOptimize(result);
  }
}
BENCHMARK(callStdFunctionPointer);

void callStdFunctionPointer2(benchmark::State& state) {  // 每次循环内创建 std::function 包装函数指针
  for (auto _ : state) {
    std::function<int32_t(const int32_t&, const int32_t&)> adder(add_std_func_int32);
    auto result = std::accumulate(begin(numbers), end(numbers), 0, adder);
    benchmark::DoNotOptimize(result);
  }
}
BENCHMARK(callStdFunctionPointer2);

void callFunctionPointer(benchmark::State& state) {  // 直接使用函数指针
  for (auto _ : state) {
    auto result = std::accumulate(std::begin(numbers), std::end(numbers), 0, add_std_func_int32);
    benchmark::DoNotOptimize(result);
  }
}
BENCHMARK(callFunctionPointer);

}  // namespace

BENCHMARK_MAIN();