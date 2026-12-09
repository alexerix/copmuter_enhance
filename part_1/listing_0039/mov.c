#include <io.h>
#include "mov.h"
#include "log.h"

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
			if (r_m == 0b110)
			{
				unsigned short address;
				read = _read(fd, &address, 2);
				if (read < 0)
					return print_errno();
				if (d)
					print_formated(STDOUT, "mov %s, [%d]\n", rfe[8 * w + reg], address);
				else
					print_formated(STDOUT, "mov [%d], %s\n", address, rfe[8 * w + reg]);
				break;
			}
			if (d)
				print_formated(STDOUT, "mov %s, [%s]\n", rfe[8 * w + reg], mfe[r_m]);
			else
				print_formated(STDOUT, "mov [%s], %s\n", mfe[r_m], rfe[8 * w + reg]);
		}break;
		case 0b01:
		case 0b10:
		{
			short data;
			read = _read(fd, &data, mod);
			if (read < 0)
				return print_errno();
			if (mod == 0b01)
				data = (char)data;
			char operator = (data < 0) ? '-' : '+';
			int abs_disp = (data < 0) ? -(int)data : data;
			if (d)
				print_formated(STDOUT, "mov %s, [%s %c %d]\n", rfe[8 * w + reg], mfe[r_m], operator, abs_disp);
			else
				print_formated(STDOUT, "mov [%s %c %d], %s\n", mfe[r_m], operator, abs_disp, rfe[8 * w + reg]);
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

int mov_1(unsigned char byte_1, int fd)
{
	unsigned char byte_2;
	if (_read(fd, &byte_2, 1) < 0)
		return print_errno();

	unsigned char w		= byte_1 & 0b1;
	unsigned char mod	= (byte_2 >> 6) & 0b11;
	unsigned char r_m	= byte_2 & 0b111;

	char *size[] = {"byte", "word"};

	switch (mod)
	{
		case 0b00:
		{
			if (r_m == 0b110)
			{
				unsigned short addr;
				unsigned short data;
				if (_read(fd, &addr, 2) < 0)
					return print_errno();
				if (_read(fd, &data, 1 + w) < 0)
					return print_errno();
				print_formated(STDOUT, "mov [%d], %s %d\n", addr, size[w], data);
				break;
			}
			unsigned short data = 0;
			if (_read(fd, &data, 1 + w) < 0)
				return print_errno();
			print_formated(STDOUT, "mov [%s], %s %d\n", mfe[r_m], size[w], data);
		}break;
		case 0b01:
		case 0b10:
		{
			short disp = 0;
			if (_read(fd, &disp, mod) < 0)
				return print_errno();
			if (mod == 0b01)
				disp = (char)disp;
			unsigned short data = 0;
			if (_read(fd, &data, 1 + w) < 0)
				return print_errno();
			char operator = (disp < 0) ? '-' : '+';
			unsigned short u_disp = (disp < 0) ? -(unsigned short)disp : disp;

			print_formated(STDOUT, "mov [%s %c %d], %s %d\n", mfe[r_m], operator, u_disp, size[w], data);
		}break;
		case 0b11:
		{
			unsigned short data = 0;
			if (_read(fd, &data, 1 + w) < 0)
				return print_errno();
			print_formated(STDOUT, "mov %s, %d\n", rfe[8 * w + r_m], data);
		}break;
	}

	return 0;
}

int mov_2(unsigned char byte_1, int fd)
{
	unsigned char reg	= byte_1 & 0b111;
	unsigned char w		= (byte_1 >> 3) & 0b1;

	short data;
	int read = _read(fd, &data, 1 + w);
	if (read < 0)
		return print_errno();
	if (!w)
		data = (char)data;
	print_formated(STDOUT, "mov %s, %d\n", rfe[8 * w + reg], data);
	return 0;
}

int mov_3(unsigned char byte_1, int fd)
{
	unsigned char w = byte_1 & 0b1;

	unsigned short addr = 0;
	if (_read(fd, &addr, 2) < 0)
		return print_errno();
	print_formated(STDOUT, "mov %s, [%d]\n", rfe[8 * w], addr);
	return 0;
}

int mov_4(unsigned char byte_1, int fd)
{
	unsigned char w = byte_1 & 0b1;

	unsigned short addr = 0;
	if (_read(fd, &addr, 2) < 0)
		return print_errno();
	print_formated(STDOUT, "mov [%d], %s\n", addr, rfe[8 * w]);
	return 0;
}
