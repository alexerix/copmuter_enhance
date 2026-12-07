#include <stdio.h>
#include "disassembly.h"

int main(int argc, char **argv)
{
	int exit_status = 0;
	if (argc == 2)
	{
		if (disassembly(argv[1]) < 0)
			exit_status = 1;
	}
	else
	{
		fprintf(2, "Wrong input!\n");
		exit_status = 1;
	}
	return exit_status;
}
