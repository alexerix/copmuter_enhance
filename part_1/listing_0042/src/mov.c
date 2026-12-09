#include <unistd.h>
#include <stdio.h>

#include "mov.h"
#include "encodings.h"

int mov_r_m_reg(int fd, unsigned char byte)
{
	unsigned char d =	(byte >> 1) & 0b1;
	unsigned char w =	(byte) & 0b1;

	printf("ahoj\n");
}
