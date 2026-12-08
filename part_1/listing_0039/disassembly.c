#include <io.h>
#include <fcntl.h>

#include "disassembly.h"
#include "log.h"
#include "mov.h"

int disassembly(char *file_path)
{
	int status = 0;
	int fd = _open(file_path, _O_RDONLY);
	if (fd < 0)
		return print_errno();

	unsigned char byte_1;
	print_formated(STDOUT, "bits 16\n");
	while (1)
	{
		int read = _read(fd, &byte_1, 1);
		if (read < 0)
		{
			_close(fd);
			return print_errno();
		}
		else if (read == 0)
			break;
		if (byte_1 >> 2 == 0b100010)
			status = mov_0(byte_1, fd);
		else if (byte_1 >> 1 == 0b1100011)
			status = mov_1(byte_1, fd);
		else if (byte_1 >> 4 == 0b1011)
			status = mov_2(byte_1, fd);
		else if (byte_1 >> 1 == 0b1010000)
			status = mov_3(byte_1, fd);
		else if (byte_1 >> 1 == 0b1010001)
			status = mov_4(byte_1, fd);
	}
	if (_close(fd) < 0)
		return print_errno();
	return status;
}
