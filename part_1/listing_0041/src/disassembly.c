#include <stdio.h>
#include <io.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#include "disassembly.h"

int disassembly(const char *file_path)
{
	int err;
	int fd = _open(file_path, _O_RDONLY);
	if (fd < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
		return -1;
	}

	unsigned char byte;
	int read;
	while(1)
	{
		read = _read(fd, &byte, 1);
		if (read < 0)
			goto l_error;
		else if (read == 0)
			break;
	}
	if (_close(fd) < 0)
	{
		err = errno;
		fprintf(stderr, "%s", strerror(err));
			return -1;
	}

	return 0;

	l_error:
	err =errno;
	_close(fd);
	fprintf(stderr, "%s", strerror(err));
	return -1;
}
