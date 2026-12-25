CFLAGS = -Wall -Wextra

MANE = main
BIN = bin
SRC = src
OBJ = obj

EXEC = $(BIN)/$(NAME)

BIN_SRCS = $(wildcard $(SRC)/*.c)
LIB_SRCS = $(wildcard $(SRC)/*/*.c)
ALL_SRCS = $(BIN_SRCS) $(LIB_SRCS)

BINS = $(patsubst $(SRC)/%.c,$(BIN)/%, $(BIN_SRCS))
OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))
DEPS = $(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))

VPATH = $(SRC)

all: $(BINS)

$(BINS): $(BIN)/%: $(OBJ)/%.o $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

run: $(EXEC)
	$<

watch:
ifeq ($(OS),Windows_NT)
	@nodemon --watch src -e "*" -x "cls && make run"
else
	@find $(SRC) -type f | entr -c make run
endif

clean: 
	@$(RM) -r $(BIN) $(OBJ)

-include $(DEPS)

.PHONY: all run watch clean
