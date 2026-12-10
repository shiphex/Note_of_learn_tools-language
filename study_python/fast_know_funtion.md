---
tags:
  - Python技巧
  - 源码阅读
  - 调试技巧
aliases:
  - Python自省盲搜法
---

# 不知道函数名时的 Python 自省“盲搜”法

当只知道大致意图、记不清具体 API 名称，或者编辑器因动态类型推导失败（显示 `Any`）导致没有代码补全时，可以利用 Python 的**自省（Introspection）机制**，在终端、Jupyter 或调试控制台（Debug Console）里直接翻查对象的“功能说明书”。

## 1. 终极盲搜代码模板（带关键词过滤 + 官方摘要）

``` python
import torch.nn as nn

model = nn.Linear(2, 2)

# 把所有不带双下划线的方法打印出来，或者直接按你猜的英文词根（如 state, save, load, param）过滤
print([m for m in dir(model) if not m.startswith('_')])
```

``` python
import torch

x = torch.randn(2, 2)

# 只搜名字里带 "cpu" 或 "to" 或 "save" 的方法
print([m for m in dir(x) if 'half' in m or 'float' in m])
# 输出: ['bfloat16', 'float', 'half', 'is_floating_point', ...]
```

```python
import torch.nn as nn

obj = nn.Linear(2, 2)  # 替换成你想探索的任何未知对象（模型、张量、优化器等）

# 填入 1~2 个最朴素的英文词根（例如：state, param, cpu, grad, half, save）
keywords = ['state', 'param', 'cpu', 'cuda', 'eval', 'train']

for m in dir(obj):
    # 过滤掉下划线开头的内部属性，并按关键词匹配
    if any(k in m for k in keywords) and not m.startswith('_'):
        # 自动提取该方法官方 __doc__ 说明书的第一行摘要
        doc = (getattr(obj, m).__doc__ or '').strip().split('\n')[0]
        print(f"{m:<20} -> {doc}")
```

**运行效果示例：**
```text
cpu                  -> Move all model parameters and buffers to the CPU.
cuda                 -> Move all model parameters and buffers to the GPU.
eval                 -> Set the module in evaluation mode.
load_state_dict      -> Copy parameters and buffers from state_dict into this module and its descendants.
named_parameters     -> Return an iterator over module parameters, yielding both the name of the parameter as well as the parameter itself.
parameters           -> Return an iterator over module parameters.
state_dict           -> Return a dictionary containing references to the whole state of the module.
train                -> Set the module in training mode.
```

## 2. 核心原理拆解

* **`dir(obj)`**：Python 内置目录扫描仪，列出该对象身上挂载的所有属性与方法名（返回字符串列表）。
* **`not m.startswith('_')`**：踢掉 `__init__`、`_modules` 等以单/双下划线开头的底层内部零件，只保留公开给外部调用的正式接口。
* **`getattr(obj, m).__doc__`**：动态取出对应方法的官方文档字符串（Docstring），截取第一行即可快速扫出中文直觉，无需逐个点开看源码。

## 3. PyTorch `nn.Module` 列表快速降噪规则

> [!TIP] 扫视 `dir(model)` 时的快速忽略规律
> 当不加关键词直接列出模型的所有公开方法时，入门与常规训练阶段可直接跳过以下三类前缀，瞬间过滤掉大半干扰项：
> * **`register_*`**：挂载前向/反向传播钩子（Hook）的底层接口（如监控中间层梯度）。
> * **`get_*` / `set_*` / `add_*`**：动态增删改模型子模块的底层接口。
> * **`ipu` / `xpu` / `mtia`**：非 NVIDIA 硬件的专属设备转移接口（用 N 卡只看 `cuda` 或 `to`）。

### 只看可调用函数（排除纯属性变量）的精简写法
如果只想列出真正的“动作（方法）”而排除 `in_features`、`training` 这类纯数据属性，可以加上 `callable()` 判断：

```python
methods = [
    m for m in dir(obj)
    if not m.startswith(('_', 'register_')) and callable(getattr(obj, m))
]
```
