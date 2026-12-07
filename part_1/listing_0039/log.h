#ifndef LOG_H
# define LOG_H

# define STDIN 0
# define STDOUT 1
# define STDERR 2

# define BUFFER_SIZE 64

typedef struct BUFFER
{
	unsigned char array[BUFFER_SIZE];
	unsigned int capacity;
	unsigned int written;
} BUFFER;

int print_formated(int fd, const char *fmt, ...);
int print_errno(void);

#endif
