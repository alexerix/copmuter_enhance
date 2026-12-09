#include <stdio.h>

#include "disassembly.h"

int main(int argc, char **argv)
{
	if (argc == 2)
	{
		if (disassembly(argv[1]) < 0)
			return 1;
	}
	else
	{
		fprintf(stderr, "wrong input!\n");
		return 1;
	}
	return 0;
}
