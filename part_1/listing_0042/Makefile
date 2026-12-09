NAME = prog

CC = gcc

INCLUDE_DIR = include
BIN_DIR = bin

CFLAGS = -I$(INCLUDE_DIR)

SRCS = 	src/main.c \
		src/disassembly.c \
		src/encodings.c \
		src/mov.c

OBJS = $(SRCS:src/%.c=$(BIN_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME)

$(BIN_DIR)/%.o: src/%.c | $(BIN_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BIN_DIR):
	mkdir $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)

fclean: clean
	rm -f $(NAME)

.PHONY: all fclean clean
