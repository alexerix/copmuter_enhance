#include "disassembly.h"
#include "log.h"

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
		print_formated(STDERR, "Wrong input!\n");
		exit_status = 1;
	}
	return exit_status;
}
