#include <stdarg.h>
#include <io.h>
#include <errno.h>
#include <string.h>

#include "log.h"

static void put_char(int fd, BUFFER *buffer, char c);
static void put_str(int fd, BUFFER *buffer, const char *str);
static void put_int(int fd, BUFFER *buffer, int n);

int print_formated(int fd, const char *fmt, ...);
int print_errno(void);

int print_errno(void)
{
	int err = errno;
	print_formated(STDERR, "%s\n", strerror(err));
	return -1;
}

int print_formated(int fd, const char *fmt, ...)
{
	BUFFER buffer = {0};

	va_list args;
	va_start(args, fmt);

	while (1)
	{
		if (*fmt == '%' || *fmt == '\0')
		{
			if (*fmt++ == '\0')
			{
				_write(fd, buffer.array, buffer.capacity);
				buffer.written += buffer.capacity;
				break;
			}
			while(*fmt >= 9 && *fmt <= 13 || *fmt == 32)
				fmt++;
			if (*fmt == 's')
				put_str(fd, &buffer, va_arg(args, const char*));
			else if (*fmt == 'd')
				put_int(fd, &buffer, va_arg(args, int));
			else if (*fmt == 'c')
				put_char(fd, &buffer, va_arg(args, int));
			else
				break;
			fmt++;
		}
		put_char(fd, &buffer, *fmt++);
	}
	va_end(args);
	return buffer.written;
}

static void put_str(int fd, BUFFER *buffer, const char *str)
{
	while(*str)
		put_char(fd, buffer, *str++);
}

static void put_char(int fd, BUFFER *buffer, char c)
{
	if (buffer->capacity == BUFFER_SIZE)
	{
		_write(fd, buffer->array, buffer->capacity);
		buffer->capacity = 0;
	}
	buffer->array[buffer->capacity++] = c;
}

static void put_int(int fd, BUFFER *buffer, int nb)
{
	if (nb < 0)
	{
		put_char(fd, buffer, '-');
		nb *= -1;
	}
	int pow = 1;
	while (nb / pow >= 10)
		pow *= 10;
	while (pow)
	{
		put_char(fd, buffer, '0' + nb / pow);
		nb %= pow;
		pow /= 10;
	}
}
