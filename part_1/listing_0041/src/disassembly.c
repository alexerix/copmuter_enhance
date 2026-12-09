#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#include "disassembly.h"
#include "add_sub_cmp.h"
#include "jmp.h"

int disassembly(const char *file_path)
{
	int err, status = 0;
	int fd = _open(file_path, _O_RDONLY);
	if (fd < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
		return -1;
	}

	printf("bits 16\n");
	unsigned char byte;
	int read;
	while(1)
	{
		read = _read(fd, &byte, 1);
		if (read < 0)
			goto l_error;
		else if (!read)
			break;
		if (byte >> 2 == 0b000000 ||
			byte >> 2 == 0b001010 ||
			byte >> 2 == 0b001110)
			status = add_sub_cmp_0(fd, byte);
		else if (byte >> 2 == 0b100000)
			status = add_sub_cmp_1(fd, byte);
		else if (byte >> 1 == 0b0000010 ||
				 byte >> 1 == 0b0010110 ||
				 byte >> 1 == 0b0011110)
			status = add_sub_cmp_2(fd, byte);
		else if (byte >> 4 == 0b0111)
			status = jmp(fd, byte);
		else if (byte >> 2 == 0b111000)
			status = loop(fd, byte);
	}
	if (_close(fd) < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
			return -1;
	}

	return status;

	l_error:
	err =errno;
	_close(fd);
	fprintf(stderr, "%s", strerror(err));
	return -1;
}
