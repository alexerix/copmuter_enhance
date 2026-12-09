#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>

#include "disassembly.h"
#include "mov.h"

int disassembly(const char *file_path)
{
	int err, status = 0;
	int fd = open(file_path, _O_RDONLY);
	if (fd < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
		return -1;
	}

	unsigned char byte;
	int read;

	while (1)
	{
		read = read(fd, &byte, 1);
		if (read < 0)
			goto error;
		else if (!read)
			break;

		if (byte >> 2 == 0b100010)
			status = mov_r_m_reg(fd, byte);
	}

	if (close(fd) < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
		return -1;
	}

	return status;

	error:
	err = errno;
	fprintf(stderr, "%s", strerror(err));
	_close(fd);
	return -1;
}
