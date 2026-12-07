#include <io.h>
#include "mov.h"
#include "log.h"

#include <stdio.h>
char *mfe[] = {"bx + si", "bx + di", "bp + si", "bp + di", "si", "di", "bp", "bx"};
char *rfe[] = {"al", "cl", "dl", "bl", "ah", "ch", "dh", "bh", "ax", "cx", "dx", "bx", "sp", "bp", "si", "di"};

int mov_0(unsigned char byte_1, int fd)
{
	unsigned char byte_2;
	int read = _read(fd, &byte_2, 1);
	if (read < 0)
		return print_errno();

	unsigned char d		= (byte_1 >> 1) & 0b1;
	unsigned char w		= (byte_1) & 0b1;
	unsigned char mod	= (byte_2 >> 6) & 0b11;
	unsigned char reg	= (byte_2 >> 3) & 0b111;
	unsigned char r_m	= (byte_2) & 0b111;

	switch (mod)
	{
		case 0b00:
		{
			if (d)
				print_formated(STDOUT, "mov %s, [%s]\n", rfe[8 * w + reg], mfe[r_m]);
			else
				print_formated(STDOUT, "mov [%s], %s\n", mfe[r_m], rfe[8 * w + reg]);
		}break;
		case 0b01:
		{
			unsigned char d8;
			read = _read(fd, &d8, 1);
			if (read < 0)
				return print_errno();
			if (d)
				print_formated(STDOUT, "mov %s, [%s + %d]\n", rfe[8 * w + reg], mfe[r_m], d8);
			else
				print_formated(STDOUT, "mov [%s + %d], %s\n", mfe[r_m], d8, rfe[8 * w + reg]);
		}break;
		case 0b10:
		{
			unsigned short d16;
			read = _read(fd, &d16, 2);
			if (read < 0)
				return print_errno();
			if (d)
				print_formated(STDOUT, "mov %s, [%s + %d]\n", rfe[8 * w + reg], mfe[r_m], d16);
			else
				print_formated(STDOUT, "mov [%s + %d], %s\n", mfe[r_m], d16, rfe[8 * w + reg]);
		}break;
		case 0b11:
		{
			if (d)
				print_formated(STDOUT, "mov %s, %s\n", rfe[8 * w + reg], rfe[8 * w + r_m]);
			else

				print_formated(STDOUT, "mov %s, %s\n", rfe[8 * w + r_m], rfe[8 * w + reg]);
		}break;
	}
	return 0;
}

int mov_2(unsigned char byte_1, int fd)
{
	unsigned char reg	= byte_1 & 0b111;
	unsigned char w		= (byte_1 >> 3) & 0b1;

	short data;
	int size = 1 + w;
	int read = _read(fd, &data, size);
	if (read < 0)
		return print_errno();
	if (!w)
		data = (char)data;
	print_formated(STDOUT, "mov %s, %d\n", rfe[8 * w + reg], data);
	return 0;
}
