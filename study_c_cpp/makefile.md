## L1

### 基本语法

一个完整的规则通常由三部分组成：

``` makefile
目标 (Target) : 依赖条件 (Prerequisites)
	命令 (Recipe / Command)  # 注意：这一行开头必须是一个 Tab 键，不能是空格
```
- run（目标 Target）。 你想要实现的目标动作或要生成的文件名（当你在终端输入 make run 时，Make 就会寻找这个目标）。
- :（冒号）。 分隔符，表示“依赖于”或“需要前置条件”。
- main（依赖 Prerequisites）。 执行 run 之前必须先存在（或先构建好）的东西。在这里通常指编译好的可执行文件 main。

它的执行逻辑，运行 make run 时，Make 会按以下步骤工作：
1. 检查依赖。 Make 看到 run 依赖于 main，就会先去检查当前目录下有没有 main 文件，或者 main 是否需要重新编译。
2. 递归构建。 如果 main 不存在（或者它的源代码被修改过），Make 会自动去寻找生成 main 的那条规则（例如 main: main.c），先把 main 编译出来。
3. 执行命令。 确保 main 准备就绪后，Make 才会执行 run: 下方的命令（比如 ./main 来运行程序）。

``` makefile
# 规则 1：生成可执行文件 main，它依赖于 main.c
main: main.c
	gcc main.c -o main

# 规则 2：运行程序，它依赖于 main（确保先编译再运行）
run: main
	./main

.PHONY: run
```

### .PHONY:
- 为什么通常会加上 .PHONY: run？  
  
因为 run 不是一个真正的文件名，而是一个“动作”（伪目标）。加上 .PHONY: run 是为了告诉 Make：“不要去硬盘上找名叫 run 的文件，每次我输入 make run 时，只要 main 准备好了，就直接执行下面的命令。”（否则，如果目录里恰巧有个叫 run 的文件，这条规则就会失效）。



### make 自动查找

make 可以自动查找

只使用 
``` makefile
main:
```
或
``` makefile
main: main.c
```
可做到自动查找

实现类似于
``` makefile
main: main.c
    cc main.c -o main
```

### CFLAGS
CFLAGS（C Compiler Flags）用于指定传递给 C 编译器（如 gcc）的编译选项：
- 优化级别。 使用 -O0（不优化，默认）、-O1、-O2（推荐的发布优化）或 -Os（优化代码体积）来控制程序性能和大小。
- 调试信息。 使用 -g 在生成的文件中保留调试符号，方便后续使用 GDB 进行断点调试。
- 警告控制。 使用 -Wall 开启大部分常见警告，或配合 -Werror 将所有警告视为错误并中断编译，以保证代码质量。
- 头文件搜索路径。 使用 -I/path/to/include 告诉编译器去哪里寻找自定义的 .h 头文件。
- 宏定义。 使用 -DDEBUG 等参数，相当于在代码中全局添加了 #define DEBUG。
- 语言标准与架构。 使用 -std=c11 指定 C 语言标准，或使用 -fPIC 生成位置无关代码（制作动态库时常用）。

示例：
``` makefile
CC = gcc
# 开启所有警告、添加调试信息、使用 O2 优化、指定头文件目录
CFLAGS = -Wall -g -O2 -I./include

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o
```

变量名	适用阶段 / 对象	常见参数示例
CFLAGS	C 编译器（编译 .c 文件）	-Wall、-g、-O2、-I./inc
CXXFLAGS	C++ 编译器（编译 .cpp 文件）	-std=c++17、-Wall、-O2
CPPFLAGS	预处理器（C 和 C++ 通用）	-I./inc、-DDEBUG
LDFLAGS	链接器（指定库文件路径及链接选项）	-L./lib、-Wl,-rpath=...
LDLIBS / LIBS	链接器（指定具体要链接的库名称）	-lpthread、-lm


### CC
CC（C Compiler）用于指定编译 C 语言源代码所使用的编译器程序:
- 默认值。 如果你在 Makefile 中没有显式定义 CC，Make 在绝大多数 Unix/Linux 系统中的默认值为 cc（通常软链接到系统默认的 gcc 或 clang）。
- 常见赋值。
	- 本地编译：CC = gcc 或 CC = clang
	- 交叉编译（嵌入式开发常用）：CC = arm-linux-gnueabihf-gcc 或 CC = aarch64-linux-gnu-gcc

支持命令行覆盖。 在执行 make 命令时，你可以直接在终端临时覆盖 CC 的值，而无需修改 Makefile 文件本身：
``` bash
make CC=clang
```

``` makefile
CC = gcc
CFLAGS = -Wall -O2

# 链接阶段：使用 $(CC) 将 .o 文件链接成最终程序
app: main.o utils.o
	$(CC) main.o utils.o -o app

# 编译阶段：使用 $(CC) 和 $(CFLAGS) 将 .c 编译为 .o
main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o
```


变量名	含义	默认值	常见自定义值
CC	C 编译器	cc	gcc、clang、arm-none-eabi-gcc
CXX	C++ 编译器	g++	g++、clang++
AS	汇编器	as	nasm、arm-linux-gnueabihf-as
AR	静态库打包工具	ar	ar、arm-linux-gnueabihf-ar

### &&
逻辑“与”（AND）操作符


### $(变量名)
这种结构叫做“变量引用”（或变量展开）

- RM 是内置变量。 Make 工具内部已经默认定义了一个叫 RM 的变量，它的默认值是 rm -f（强制删除文件，且忽略不存在的文件报错）。
- $(RM) 进行替换。 当 Make 运行到这一行时，会把 $(RM) 替换成它的值 rm -f。
- 最终执行的命令。 整行命令就变成了在终端执行 rm -f ./main。

为什么不直接写 rm -f？

- 跨平台兼容性。 在 Linux/macOS 下删除命令是 rm -f，但在 Windows 下可能是 del。使用 $(RM) 可以让 Makefile 在不同系统或环境下自动适配，或者方便你在顶部统一修改。
- 安全省心。 直接写 rm ./main 时，如果 ./main 文件不存在，Make 会报错并中断执行；而内置的 $(RM) 自带 -f 参数，即使文件不存在也能安静地完成清理。


常见的括号写法对比

在 Makefile 中，引用变量有两种写法，功能完全一样：
- $(变量名)（最推荐）： 例如 $(CC)、$(CFLAGS)、$(RM)。这是最标准、可读性最高的写法。
- ${变量名}： 例如 ${CC}。和圆括号效果完全相同，只是个人或团队的代码风格偏好不同。


### all:
在 Makefile 里，最常见的是带依赖的写法（如 all: main），但单独写 all: 主要有这几种情况：
- 占位 / 兜底目标。 Make 默认会执行 Makefile 里的第一个目标。如果作者把 all: 放在最前面，只是为了占住“默认入口”这个位置，之后再通过其他方式往里面补依赖。
- 延迟填充依赖（双冒号或后续追加）。 有时会在前面先写一个声明，或者配合 all:: 规则在文件不同位置追加构建任务。
- 模板残留 / 还没写完。 很多脚手架或教学示例里，写 all: 是留给你填 main、libfoo.a 等最终产物的。


## L2

### entr(Linux) \ nodemon(windows)
一个第三方命令行工具（Event Notify Test Runner），专门用来监听文件变动。它接收前面传来的文件列表，并持续盯着这些文件。


``` makefile
watch:
	ls *.c | entr -c make run
```
- watch:：一个伪目标（动作名称）。你在终端输入 make watch 就会启动这个监听模式。
- ls *.c：列出当前目录下所有的 .c 文件（比如 main.c、utils.c），把它们的文件名列表输出。
- |（管道符）：把前面 ls *.c 找到的文件列表，作为输入传递给后面的 entr 命令。
- entr：一个第三方命令行工具（Event Notify Test Runner），专门用来监听文件变动。它接收前面传来的文件列表，并持续盯着这些文件。
- -c: 清理屏幕
- make run：一旦 entr 发现列表里的任何一个 .c 文件被修改并保存了，它就会立刻自动执行 make run（触发编译并运行你的程序）。


实际开发体验

1. 你在终端运行一次 make watch，终端会进入挂起监听状态。
2. 你去编辑器里修改 main.c 并按下 Ctrl + S 保存。
3. 终端里会自动触发 make run，瞬间完成编译并打印出最新的运行结果。
4. 想退出监听时，在终端按 Ctrl + C 即可。

windows 下的替代
``` makefile
.PHONY: watch
watch:
	nodemon -e c,h -x "cls && make run"
```
- -e c,h（Extensions）： 指定要监听的文件后缀名。这里表示只要当前目录及子目录下的 .c 或 .h 文件发生修改并保存，就会触发动作（如果你只想监听 .c，改成 -e c 即可）。
- -x "make run"（Exec）： 指定触发后要执行的非 Node.js 命令。因为 nodemon 默认是用 node 去运行文件的，所以执行 make run 必须加上 -x 参数。
- cls（Windows CMD / PowerShell 默认清屏命令）先清空屏幕。
- && 表示前一条命令成功后再执行后面的 make run。


由于 Windows 环境（CMD / PowerShell / Git Bash / MinGW）的差异，确保以下 3 点能避开常见报错：
1. 可执行文件的后缀（.exe）。
在 Windows 下编译生成的程序默认带有 .exe 后缀，确保你的 run 规则里运行的是 ./main.exe（或 main.exe），而不是 Linux 下的 ./main：
``` makefile
run: main.exe
	./main.exe
```
2. 全局安装 nodemon。
确保你已经在终端里通过 npm 全局安装了 nodemon（运行 nodemon -v 能正常输出版本号）：
``` bash
npm install -g nodemon
```
3. 避免死循环监听。
nodemon 默认会监听当前目录的所有文件变化（受 -e 过滤）。因为我们已经用 -e c,h 限定了只看源码文件，所以编译生成 main.exe 或 .o 文件时不会误触发新一轮的无限重启。


### @
@ 符号用于关闭命令回显（静默执行），Make 只会执行这条命令并输出它的运行结果，而不会在终端里把这条命令本身打印出来。

- 提示信息（echo）： 在编译前后打印状态提示，比如 @echo "正在编译..."，避免出现两行重复的文字。
- 辅助动作（清屏、删除、创建目录）： 比如前面提到的 @cls 或 @rm -f *.o，这些清理或清屏动作本身不需要在屏幕上留下执行记录。
- 保持输出整洁： 当 make run 运行你的程序时，写 @./main.exe 可以让终端直接显示程序的输出，而不会在第一行多出一个 ./main.exe 的干扰信息。
- 临时查看被隐藏的命令（调试技巧）：如果你在别人写的 Makefile 里看到很多 @，想调试看看到底执行了什么命令，不需要去删掉 @，只需在终端加上 -n（只打印不执行）或 --trace 参数即可


## L3

### 多文件编译规则
``` makefile
main: main.c rng.c
	cc main.c rng.c -o main
```
- main（目标）： 最终生成的程序名（在 Windows 下运行通常会自动生成 main.exe）。
- main.c rng.c（多个依赖）： 表明生成 main 同时依赖这两个源文件。只要其中任何一个文件被修改过，下次运行 make 时就会重新编译；如果两个文件都没改过，Make 会直接提示 main 已是最新，跳过编译。
- cc main.c rng.c -o main（执行命令）：
	- cc：调用系统默认的 C 编译器（如 GCC 或 Clang）。
	- main.c rng.c：把这两个文件同时交给编译器处理并链接到一起（例如 main.c 里调用了 rng.c 中定义的随机数函数）。
	- -o main：指定输出（Output）的可执行文件名为 main。

拓展：
``` makefile
main: rng.c
```
main: rng.c 能成功运行并生成 main，是因为 Make 触发了内置的“隐式规则（Implicit Rules）”。


拓展：
``` makefile
CC = gcc
CFLAGS = -Wall -O2

# 使用变量替换硬编码，$@ 代表目标(main)，$^ 代表所有依赖(main.c rng.c)
main: main.c rng.c
	$(CC) $(CFLAGS) $^ -o $@
```

- $^：Makefile 的内置自动变量，代表冒号右边所有的依赖文件（即 main.c rng.c）。
- $@：Makefile 的内置自动变量，代表冒号左边的目标文件（即 main）。


### make <command_1> <command_2>
- 当在终端输入 make clean all（即 make <目标1> <目标2>）时，Make 会严格按照你从左到右书写的顺序，依次独立执行每一个目标。
- 这种写法在日常开发中非常高频，最经典的用法就是 make clean all（彻底重新构建）或 make clean run（清理后重新编译并运行）。


## L4

### VPATH
在配置了 VPATH = src 后，Make 会自动去 src 目录下查找源文件（.c）和头文件（.h），但编译器（如 gcc）在执行编译命令时并不会自动继承 VPATH 的路径。


### 路径匹配
- `ls *.c | entr -c make run` 要改成 `ls src/*.c | entr -c make run`
-  nodemon 默认会递归监听当前目录及所有子目录，` @nodemon -e c -x "cls && make run"` 不改也有用

拓展
`@ls src/*.c | entr -c make run` 改成 `@find src -type f | entr -c make run`

直接解决了同时监听 .c 和 .h 文件的需求。使用 @find src -type f 会递归找出 src 文件夹下的所有普通文件。

若为 Windows 平台的 `@nodemon -e c -x "cls && make run"` 改成：
- `@nodemon --watch src -e * -x "cls && make run"`
  1. --watch src（关键）：因为你已经把源文件都放入 src 了，如果只把 -e c 改成 -e * 而不加 --watch src，那么每次执行 make run 生成 main.exe 或 .o 文件时，nodemon 都会检测到根目录文件变化，从而陷入“编译 -> 生成 exe -> 触发重启 -> 再次编译”的无限死循环。限制它只盯住 src 目录可以彻底避免这个问题。
  2. -e *：代表监听 src 目录下的所有文件扩展名（包括 .c、.h 以及其他任何你放进去的配置文件或资源）。
  3. 若想在 git bash 中使用需将 `-e *` 改成 `-e "*"`
- `@nodemon -e c,h,Makefile -x "cls && make run"`
  - 以后在 src 以外的目录（比如根目录的 Makefile）也想监听，不想被 .o 或 .exe 触发死循环，也可以通过逗号列出所有允许的扩展名（中间不要加空格）。
  

## L5

### 并行编译
使用命令 `cc src/main.c -c` 只编译不链接，得到 `main.o`：
- src/main.c：告诉编译器去 src 文件夹里找源文件。
- -c：只编译成目标文件（默认会在当前根目录生成 main.o），不进行链接。
- 使用 `cc main.o rng.o -o main` 链接命令可以直接正常执行（前提是当前根目录下已经存在编译好的 main.o 和 rng.o）

故可根据 **依赖关系图** 并行编译：
- 因为 `.c -> .o -> .c` 的依赖关系，就可以根据 .c 文件的修改时间来判断哪些 .o 文件需要重新编译。

修改 makefile 依赖关系，如:
``` makefile
main: main.o rng.o
```
如过此时删除 `./main` 但 `main.o rng.o` 还在，使用 `make` 得到 `cc   main.o rng.o   -o main`

此时，若想彻底重新编译，需要把 .o 文件全部删除，故需在 clean 中添加 *.o：
``` makefile
clean: 
	@$(RM) ./main *.o
```


## L6

### SRC = src (BBB = bbb)

配置：
``` makefile
SRC = src
VPATH = $(SRC)
```

- 将目录名提取为变量 SRC = src 后，整个 Makefile 里的路径、编译参数、甚至跨平台文件监听命令都可以彻底解耦，以后如果把目录名改成 source，只需要改这一行就行。


### `LIB_SRCS = $(wildcard $(SRC)/*/*.c)`

`LIB_SRCS = $(wildcard $(SRC)/*/*.c)` 
- 专门用于匹配 src 下“第二层子目录”里的 .c 文件（例如 src/math/rng.c），它不会匹配直接放在 src/ 根目录下的 src/main.c 或 src/rng.c。
- 天然把入口文件（src/main.c）和模块代码（src/模块名/*.c）自动隔离开了。


`$(wildcard ...)`：
- 执行 Makefile 时，实时去硬盘上查找符合通配符规则的文件，并返回以空格分隔的完整路径列表
- *（星号）：匹配任意数量的任意字符（不包括路径分隔符 /）。
	- $(wildcard src/*.c) → 匹配 src/ 第一层的所有 .c 文件（如 src/main.c）。
	- $(wildcard src/*/*.c) → 严格匹配 src/ 第二层子目录里的 .c 文件（如 src/rng/rng.c），不会匹配第一层的 src/main.c。
- ?（问号）：匹配单个任意字符。
	- $(wildcard src/v?.c) → 匹配 src/v1.c、src/v2.c，但不匹配 src/v10.c。
- [...]（字符集）：匹配括号内的任意一个字符。
	- $(wildcard src/test[1-3].c) → 匹配 test1.c、test2.c、test3.c。
- 支持同时传入多个模式（用空格隔开）
``` makefile
# 同时获取 src/main.c 和所有二级子目录下的 .c 文件
SRCS = $(wildcard $(SRC)/main.c $(SRC)/*/*.c)
```

一个调试技巧：
``` makefile
debug:
	@echo LIB_SRCS = $(LIB_SRCS)
```
运行 make debug 就能直接打印出 LIB_SRCS 的实际展开结果，确认路径通配符是否生效。


### `VPATH = $(SRC):$(SRC)/rng` `VPATH = $(SRC):$(wildcard $(SRC)/*)`

用冒号 : 分隔多个路径是 GNU Make 对 VPATH 的原生支持（空格也可以，但 : 是最传统、最标准的 POSIX 风格写法）。
这意味着 Make 在查找文件时，会按顺序依次搜索：
1. 当前根目录（.）
2. src 目录
3. src/rng 目录、src/* 目录



### LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))

将 src 目录下的所有库源文件（.c）路径，批量转换成 obj 目录下的对应目标文件（.o）路径，并保持原有的子目录结构不变。

- 语法拆解  
	`$(patsubst <原模式>, <目标模式>, <文本列表>)` 是 GNU Make 的模式替换函数（Pattern Substitution），包含 3 个参数：  
	- 参数 1（$(SRC)/%.c）：匹配模式。其中 % 是通配符，代表中间任意长度的字符串（包括子文件夹路径）。
	- 参数 2（$(OBJ)/%.o）：替换后的模式。Make 会把参数 1 中 % 匹配到的内容原封不动地填到这里。
	- 参数 3（$(LIB_SRCS)）：要处理的源文件列表。

- 实际转换过程示例  
	假设你前面已经定义了 SRC = src、OBJ = obj，且扫描出的 LIB_SRCS 为 src/rng/rng.c src/math/calc.c：
	1. 匹配 src/rng/rng.c 时，% 捕获到了 rng/rng。
	2. 套入目标模式 obj/%.o 后，输出 obj/rng/rng.o。
	3. 最终 LIB_OBJS 的值变为：obj/rng/rng.o obj/math/calc.o。


### 寻找依赖
``` makefile
$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@
```
假设当前正在编译 obj/rng/rng.o：
- `$(OBJ)/%.o: $(SRC)/%.c`：模式匹配规则。`%` 会自动捕获路径中的 `rng/rng`，从而将目标 `obj/rng/rng.o` 精准关联到源文件 `src/rng/rng.c`。
- `@mkdir -p $(@D)`：
	- `$(@D)` 是 GNU Make 的内置自动变量，专门用于提取目标文件的目录部分（即 `obj/rng`）。
	- `@` 符号让 Make 执行这条命令时不把命令本身打印到终端屏幕上，保持输出清爽。
	- `-p` 参数确保即使父目录 `obj` 不存在时，也能一次性递归创建 `obj/rng`；如果目录已经存在，也不会报错。
- `$(CC) $(CFLAGS) -c $< -o $@`：
	- `$<` 代表第一个依赖文件 `（src/rng/rng.c）`。
	- `$@` 代表目标文件 `（obj/rng/rng.o）`。



## L7

### -MMD

-MMD 是 GCC 和 Clang 编译器的预处理器参数，它的作用是在编译生成 .o 目标文件的同时，顺便自动生成一个记录所有“用户头文件依赖”的 .d 文件。
使用命令行查看：
``` makefile
$(CC) $(CFLAGS) -MMD -c $< -o $@
```

``` bash
tail -n9999 obj/*/*.d

==> obj/rng/rng.d <==
obj/rng/rng.o: src/rng/rng.c src/rng/rng.h

==> obj/vec/vec.d <==
obj/vec/vec.o: src/vec/vec.c src/vec/vec.h
```

为什么用 -MMD 而不是 -MD？（重要区别）

编译器其实有两个相似的参数，千万别用错：
- -MD：会把系统头文件（比如 <stdio.h>、<stdlib.h>）也全部写进 .d 文件里。这会导致 .d 文件极其庞大，拖慢 make 每次检查依赖的速度（系统库几乎不可能被你修改）。
- -MMD（多了一个 M，代表仅用户头文件）：自动忽略 <...> 引入的系统头文件，只记录用 "..." 或 -I 引入的你自己的项目头文件，生成的 .d 文件非常干净高效。


### $<
$< 是 GNU Make 的自动变量，代表当前规则中的“第一个依赖文件”（带路径）。
- 假设正在编译 obj/rng/rng.o，依赖是 src/rng/rng.c（以及如果有的话，后续跟在后面的头文件或额外依赖）。
- $< 会变成 src/rng/rng.c。
- $@ 会变成 obj/rng/rng.o。

### $^

变量	含义	常见场景
$<	第一个依赖文件	写 .c -> .o 编译规则（只吃一个源文件）
$@	当前规则的目标文件	-o $@ 指定输出文件名
$^	所有依赖文件（去重）	链接阶段 $(CC) $^ -o $@，把所有 .o 拼在一起
$?	比目标更新的依赖文件	增量打包、归档时只处理改过的部分
$(@D)	目标文件所在的目录	@mkdir -p $(@D) 先建好 obj/rng 目录


### -include $(DEPS)
-include $(DEPS) 的作用是让 Make 在运行时自动读取所有 .d 头文件依赖文件；而最前面的短横线 - 则是为了防止首次编译（.d 文件还不存在）时报错中断。
把这行代码拆开来看，有 3 个关键设计细节：

1. 为什么要加短横线 -？

• 如果写 include $(DEPS)（不带 -）：当你第一次执行 make，或者刚执行完 make clean 时，obj/ 目录下还没有生成任何 .d 文件。Make 会直接报错 No such file or directory 并停止编译。
• 加上 - 变成 -include $(DEPS)：它的意思是“尝试读取这些文件；如果找不到，安静地忽略，继续往下编译”。等这一轮编译跑完，GCC 的 -MMD 参数自然就会把 .d 文件全部生成出来；下次再运行 make 时，-include 就能顺利读到它们了。

2. 必须放在 Makefile 的最底部（极其重要）

-include $(DEPS) 一定要写在 Makefile 的末尾，绝对不能放在顶部。
• 原因：Make 默认把文件中出现的第一条规则作为默认目标（即你直接输入 make 时执行的目标）。
• 如果你把 -include $(DEPS) 放在开头，一旦 .d 文件已经存在，Make 读到的第一条规则就会变成 obj/main.o: src/main.c ...，导致你直接敲 make 时只编译 main.o 而不链接生成最终的 main 可执行文件。


### $(BINS): $(BIN)/%: $(OBJ)/%.o $(OBJS)
这是 GNU Make 中的“静态模式规则”（Static Pattern Rule）。用两个冒号把一条规则拆成了三部分，专门用来“精准限定”模式匹配的作用范围。

1. 语法结构拆解

它的通用公式是：<目标列表>: <目标模式>: <依赖模式>
对照你的代码 $(BINS): $(BIN)/%: $(OBJ)/%.o $(OBJS)：
• 第一部分 $(BINS)（目标列表）：明确指定这条规则只对 $(BINS) 里的文件生效（例如 bin/main bin/test）。
• 第二部分 $(BIN)/%（目标模式）：从目标列表中提取 % 通配符部分。比如对于 bin/main，% 就提取出 main。
• 第三部分 $(OBJ)/%.o $(OBJS)（依赖模式）：把提取出来的 % 填进去，生成每个目标各自的依赖。
	• bin/main 依赖：obj/main.o + 公共模块 $(OBJS)
	• bin/test 依赖：obj/test.o + 公共模块 $(OBJS)


### $(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@ 是链接阶段的最终命令，把目标文件和依赖库打包成可执行程序（如 bin/main）。
按从左到右的顺序拆解，每个部分都各司其职：
• $(CC)：调用的编译器/链接器（如 cc、gcc、clang）。
• $(LDFLAGS)：链接器选项（放在目标文件前面）。常见的是 -L 指定库搜索路径（如 -Llibs），或 -Wl,... 传给底层链接器的参数。
• $^：所有去重后的依赖文件，对应规则里的 obj/main.o $(OBJS)（比如 obj/main.o obj/rng/rng.o）。
• $(LDLIBS)：要链接的库（必须放在 $^ 后面）。常见的是 -lm（数学库）、-lpthread（线程库）。
• -o $@：指定输出文件路径，也就是当前目标（如 bin/main）。













