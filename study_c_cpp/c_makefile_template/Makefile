CFLAGS = -Wall -Wextra

VPATH = src

all: main

main: main.o rng.o

run: main
	@./main

watch:
ifeq ($(OS),Windows_NT)
	@nodemon --watch src -e "*" -x "cls && make run"
else
	@find src -type f | entr -c make run
endif

clean: 
	@$(RM) ./main *.o

.PHONY: all run watch clean