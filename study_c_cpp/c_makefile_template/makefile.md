``` flowchart TD
    A["执行 make all"] --> B["① 展开变量<br/><br/>CFLAGS = -Wall -Wextra<br/>BIN = bin<br/>SRC = src<br/>OBJ = obj"]

    B --> C["② 收集源文件<br/><br/>BIN_SRCS = $(wildcard $(SRC)/*.c)<br/>LIB_SRCS = $(wildcard $(SRC)/*/*.c)<br/>ALL_SRCS = $(BIN_SRCS) $(LIB_SRCS)"]

    C --> D["③ 将源码路径转换为构建目标<br/><br/>BINS = $(patsubst $(SRC)/%.c,$(BIN)/%, $(BIN_SRCS))<br/>OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))<br/>DEPS = $(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))"]

    D --> E["展开结果<br/><br/>BINS = bin/main<br/>OBJS = obj/rng/rng.o obj/vec/vec.o<br/>DEPS = obj/main.d obj/rng/rng.d obj/vec/vec.d"]

    E --> F["④ 读取已有的依赖文件<br/><br/>-include $(DEPS)<br/><br/>补充各 .o 对头文件的依赖<br/>首次构建时 .d 不存在也不报错"]

    F --> G["⑤ 找到请求的目标<br/><br/>all: $(BINS)<br/><br/>即：all: bin/main"]

    G --> H["⑥ 展开链接规则的依赖<br/><br/>$(BINS): $(BIN)/%: $(OBJ)/%.o $(OBJS)<br/><br/>即：<br/>bin/main: obj/main.o obj/rng/rng.o obj/vec/vec.o"]

    H --> I["取下一个需要检查的 .o<br/><br/>obj/main.o<br/>obj/rng/rng.o<br/>obj/vec/vec.o"]

    I --> J{"这个 .o 不存在<br/>或源码、头文件比它新？"}

    J -- 是 --> K["⑦ 用模式规则编译<br/><br/>$(OBJ)/%.o: $(SRC)/%.c<br/>　@mkdir -p $(@D)<br/>　$(CC) $(CFLAGS) -MMD -c $&lt; -o $@"]

    K --> L["例如编译 rng.c 时展开为<br/><br/>mkdir -p obj/rng<br/>cc -Wall -Wextra -MMD -c src/rng/rng.c -o obj/rng/rng.o<br/><br/>生成 rng.o 和 rng.d"]

    J -- 否 --> M{"三个 .o 都检查完了？"}
    L --> M

    M -- 否 --> I
    M -- 是 --> N{"bin/main 不存在<br/>或任一 .o 比它新？"}

    N -- 是 --> O["⑧ 执行链接规则的命令<br/><br/>@mkdir -p $(@D)<br/>$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@"]

    O --> P["当前参数为空时，展开为<br/><br/>mkdir -p bin<br/>cc obj/main.o obj/rng/rng.o obj/vec/vec.o -o bin/main"]

    P --> Q["make all 完成"]
    N -- 否，已有最新程序 --> Q
```