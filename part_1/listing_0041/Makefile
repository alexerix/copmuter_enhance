NAME = prog

CC = cl

CFLAGS = /nologo /Iinclude

BIN_DIR = bin

SRCS =	src\main.c	\
		src\disassembly.c

HDRS =	include\disassembly.h

OBJS_TMP = $(SRCS:src\=bin\)
OBJS = $(OBJS_TMP:.c=.obj)



all: $(NAME)

$(NAME): $(OBJS)
	$(CC) /nologo $** /Fe$@

$(OBJS): $(HEADERS)

{src}.c{$(BIN_DIR)}.obj::
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)
	$(CC) $(CFLAGS) /Fo$(BIN_DIR)\ /c $<

clean:
	@if not exist $(BIN_DIR) rmdir /s /q $(BIN_DIR)

fclean: clean
	@if exist $(NAME) del /q $(NAME)

re: fclean all
