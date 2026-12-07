NAME = prog

CC = cl

SRCS =	listing_0039.c	\
		disassembly.c	\
		log.c			\
		mov.c

HDRS =	disassembly.h	\
		log.h			\
		mov.h

OBJS =$(SRCS:.c=.obj)

build: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) /Fe$(NAME)

%.obj: srcs/%.c $(HDRS)
	$(CC) /c $(HDRS) $< /Fo$@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME).exe

.PHONY: build clean fclean
