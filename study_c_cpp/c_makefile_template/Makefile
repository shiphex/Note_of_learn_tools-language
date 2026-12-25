CFLAGS = -Wall -Wextra

EXEC = main
SRC = src
OBJ = obj

LIB_SRCS = $(wildcard $(SRC)/*/*.c)
LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))

VPATH = $(SRC)

all: $(EXEC)

$(EXEC): $(LIB_OBJS)

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

run: $(EXEC)
	@./$(EXEC)

watch:
ifeq ($(OS),Windows_NT)
	@nodemon --watch src -e "*" -x "cls && make run"
else
	@find $(SRC) -type f | entr -c make run
endif

clean: 
	@$(RM) -r $(EXEC) $(OBJ)

.PHONY: all run watch clean

debug:
	@echo LIB_SRCS = $(LIB_SRCS)
	@echo LIB_OBJS = $(LIB_OBJS)