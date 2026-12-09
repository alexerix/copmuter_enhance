NAME = prog

CC = cl

CFLAGS = /nologo /Iinclude

BIN_DIR = bin

SRCS =	src\main.c	\
		src\disassembly.c	\
		src\add_sub_cmp.c	\
		src\field_encodings.c	\
		src\jmp.c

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
	del /q $(BIN_DIR)
	rmdir $(BIN_DIR)

fclean: clean
	del /q $(NAME).exe

re: fclean clean all
