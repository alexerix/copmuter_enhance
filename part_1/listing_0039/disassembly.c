#include <io.h>
#include <fcntl.h>

#include "disassembly.h"

int disassembly(char *file_path)
{
	unsigned char byte;
	int fd = _open(file_path, _O_RDONLY);

	return 0;
}
