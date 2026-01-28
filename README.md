# mw_tracing

Static Tracepoint

## Getting started

### 1. Usage

#### 1.1 定义Tracepoint

##### 1.1.1 CMakeLists.txt添加`mw_tracing`依赖

```cmake
```cmake
find_package(mw_tracing REQUIRED)
target_include_directories(${PROJECT_NAME} PUBLIC
  ${mw_tracing_INCLUDE_DIRS})
```

##### 1.1.2 添加Tracepoint到代码中
```shell
#include "mw_tracing/StaticTracepoint.h"

void func(int cnt) {
  MW_SDT(func, enter, cnt);
  printf("func enter\n");
  sleep(3);
}
```

#### 1.2 查看Tracepoint

```shell
# 查看所有Tracepoint
sudo bpftrace -l 'usdt:./.ws/devel/bin/mw_tracing_examples:*'

usdt:./.ws/devel/bin/mw_tracing_examples:func:enter
```

#### 1.3 触发Tracepoint

```shell
# 触发func:enter Tracepoint
$ sudo bpftrace -e 'usdt:./.ws/devel/bin/mw_tracing_examples:func:enter { printf("func enter: %d\n", arg0); }'
Attaching 1 probe...
func enter: 221
func enter: 222
```



