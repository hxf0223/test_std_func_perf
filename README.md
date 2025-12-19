# README #

## 依赖 ##

依赖`Google Benchmark`库进行性能测试。

```bash
git clone https://github.com/google/benchmark.git
git clone https://github.com/google/googletest.git benchmark/googletest

mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=RELEASE
make -j

# 如果想全局安装就接着运行下面的命令
sudo make install
```

## 测试及结果 ##

测试`CPU`：`Intel(R) Core(TM) i5-8260U`，4核8线程，`Ubuntu 24.04`系统，`gcc 13.3` / `C++ 20`。测试数据样本量：100K 次调用。

* `callStdFunction`：`std::function`使用`Lambda`生成编译内联
* `callFunctionPointer`：直接调用函数指针
* `callStdFunctionPointer`：使用 `std::function` 包装函数指针后调用
* `callStdFunctionPointer2`：使用 `std::function` 包装函数指针，且每次Benchmark构建`std::function`

| 测试项                  | CPU时间 / ns | Iterations | 平均时间 / ns | Delta / ns |
| ----------------------- | ------------ | ---------- | ------------- | ---------- |
| callStdFunction         | 174077       | 4006       | 43.5          | -21.5      |
| callFunctionPointer     | 217675       | 3175       | 68.6          | 0          |
| callStdFunctionPointer  | 233141       | 2999       | 77.7          | 9.1        |
| callStdFunctionPointer2 | 252344       | 2724       | 92.6          | 24.0       |

即，调用`std::function`包装的函数指针相比直接调用函数指针，平均多耗时约`9.1 ns`。而构建`std::function`的开销，平均多耗时约(24-9.1)=`14.9 ns`。

## 参考 ##

* [Investigation into std::function's performance](https://gist.github.com/wurzlphi/aa477830a19b11800b77e4c0858e0565)
* [How much overhead does a call through boost::function incur?](https://www.boost.org/doc/libs/1_45_0/doc/html/function/faq.html#id1284915)
