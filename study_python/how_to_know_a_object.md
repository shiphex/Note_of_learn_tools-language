对于任意 Python 对象（无论是普通类、第三方库封装、C 扩展对象，还是动态代理），都可以通过 Python 的内省（Introspection）机制从五个维度层层剥开它的完整结构。

1. 身份与血统（类型与继承链）

先搞清楚“它是谁”以及“它继承自谁”，这决定了它具备哪些基础能力。
```python
type(obj)              # 直接类型
type(obj).__mro__      # 继承链（方法解析顺序），看清所有父类
isinstance(obj, ...)   # 验证是否属于某个预期基类
```

1. 实例状态（对象内部存了什么数据）

绝大多数 Python 对象的数据都存在实例字典里；如果类定义了 __slots__ 优化内存，数据则存在槽位里。
```python
# 常规对象：查看实例挂载的所有属性名和值（最直接）
vars(obj)              # 等价于 obj.__dict__

# 特殊对象（无 __dict__ 时）：查看 __slots__ 定义的属性
getattr(obj, '__slots__', None)
```

3. 全量接口（属性、方法与动态特性）

vars() 只能看到实例自身存的数据，看不到类方法、继承属性或 @property 动态计算的属性。此时需要全量扫描：
```python
dir(obj)               # 列出所有可访问的属性和方法名（含继承来的）

# 进阶：用 inspect 模块按类别拆分（数据 vs 方法 vs 属性）
import inspect
inspect.getmembers(obj)                      # 返回所有 (名称, 值) 元组
inspect.getmembers(obj, inspect.ismethod)    # 只看绑定方法
inspect.getmembers(obj, lambda x: not callable(x)) # 只看非可调用的数据属性
```

1. 代码溯源（定义在哪、内部怎么写）

想知道这个对象的类或某个方法到底是在哪个文件定义的、具体逻辑是什么：
```python
import inspect

inspect.getfile(type(obj))         # 类定义所在的源码文件路径
inspect.getsource(type(obj))       # 直接打印整个类的源代码（纯 Python 类有效）
inspect.signature(obj.some_method) # 查看某个方法的参数签名（需要传什么参数）
```

1. 一键通用探针脚本（推荐收藏）

在调试（如 pdb、Jupyter 或断点调试）时，可以直接运行下面这段通用脚本，把任何陌生对象“拍一张 X 光片”：
```python
import inspect

def inspect_obj(obj, max_val_len=60):
    print(f"=== 类型: {type(obj)} ===")
    print(f"继承链: {[c.__name__ for c in type(obj).__mro__]}")
    
    # 提取实例存储的数据
    state = getattr(obj, "__dict__", {})
    if not state and hasattr(obj, "__slots__"):
        state = {s: getattr(obj, s, "<未初始化>") for s in obj.__slots__}
        
    print(f"\n--- 实例属性 ({len(state)} 个) ---")
    for k, v in state.items():
        val_str = repr(v)
        if len(val_str) > max_val_len:
            val_str = val_str[:max_val_len] + "..."
        print(f"  .{k} ({type(v).__name__}) = {val_str}")

    # 提取可调用方法（排除双下划线魔术方法）
    methods = [name for name, val in inspect.getmembers(obj, callable) if not name.startswith("__")]
    print(f"\n--- 公开方法 ({len(methods)} 个) ---")
    print(" ", ", ".join(methods))
```

# 用法示例：
# inspect_obj(any_object)
请谨慎使用此类代码。

特殊情况提示

• C 语言扩展对象（如 NumPy 数组、部分 PyTorch 底层 C++ 绑定对象）：vars(obj) 会报错或为空，inspect.getsource() 无法读取源码，此时主要依赖 dir(obj) 和 help(obj) 查看文档字符串。
• 自定义 __getattr__ 的代理/外壳对象：有些外壳拦截了属性访问，表面看 vars(obj) 只有一两个属性，但实际访问 obj.xxx 时会被动态转发到内部对象上。遇到这种情况，vars(obj) 依然是找“真正内部对象指针”的最可靠手段。

