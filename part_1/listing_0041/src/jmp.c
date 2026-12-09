#include "jmp.h"

#include <io.h>
#include <stdio.h>

int jmp(int fd, unsigned char byte_1)
{
	char type = byte_1 & 0b1111;
	char *inst;
	if (type == 0b0100)
		inst = "je";
	else if (type == 0b1100)
		inst = "jl";
	else if (type == 0b1110)
		inst = "jle";
	else if (type == 0b0010)
		inst = "jb";
	else if (type == 0b0110)
		inst = "jbe";
	else if (type == 0b1010)
		inst = "jp";
	else if (type == 0b0)
		inst = "jo";
	else if (type == 0b1000)
		inst = "js";
	else if (type == 0b0101)
		inst = "jne";
	else if (type == 0b1101)
		inst = "jnl";
	else if (type == 0b1111)
		inst = "jnle";
	else if (type == 0b0011)
		inst = "jnb";
	else if (type == 0b0111)
		inst = "jnbe";
	else if (type == 0b1011)
		inst = "jnp";
	else if (type == 0b0001)
		inst = "jno";
	else if (type == 0b1001)
		inst = "jns";

	char ip;
	if (_read(fd, &ip, 1) < 0)
		return -1;

	printf("%s $+2%+d\n", inst, ip);

	return 0;
}

int loop(int fd, unsigned char byte_1)
{
	char type = byte_1 & 0b11;
	char *inst;
	if (type == 0b10)
		inst = "loop";
	else if (type == 0b01)
		inst = "loopz";
	else if (type == 0b00)
		inst = "loopnz";
	else if (type == 0b11)
		inst = "jcxz";

	char ip;
	if (_read(fd, &ip, 1) < 0)
		return -1;
	printf("%s $+2%+d\n", inst, ip);
	return 0;
}
