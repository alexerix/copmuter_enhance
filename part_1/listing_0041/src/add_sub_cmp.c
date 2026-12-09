#include <io.h>
#include <stdio.h>

#include "add_sub_cmp.h"
#include "field_encodings.h"

int add_sub_cmp_0(int fd, unsigned char byte_1)
{
	char *inst;
	switch (byte_1 >> 3)
	{
		case 0b000:
			inst = "add";
			break;
		case 0b101:
			inst = "sub";
			break;
		case 0b111:
			inst = "cmp";
			break;
	}
	unsigned char d		= (byte_1 >> 1) & 0b1;
	unsigned char w		= (byte_1) & 0b1;

	if (_read(fd, &byte_1, 1) < 0)
		return -1;
	unsigned char mod	= (byte_1 >> 6) & 0b11;
	unsigned char reg	= (byte_1 >> 3) & 0b111;
	unsigned char r_m	= (byte_1) & 0b111;

	switch (mod)
	{
		case 0b00:
		{
			if (r_m == 0b110)
			{
				unsigned short addr;
				if (_read(fd, &addr, 2) < 0)
					return - 1;
				if (d)
					printf("%s %s, [%d]\n", inst, rfe[8 * w + reg], addr);
				else
					printf("%s [%d], %s\n", inst, addr, rfe[8 * w + reg]);
				break;
			}
			if (d)
				printf("%s %s, [%s]\n", inst, rfe[8 * w + reg], mfe[r_m]);
			else
				printf("%s [%s], %s\n", inst, mfe[r_m], rfe[8 * w + reg]);
		}break;
		case 0b01:
		case 0b10:
		{
			short disp;
			if (_read(fd, &disp, mod) < 0)
				return -1;
			if (mod == 0b01)
				disp = (char)disp;
			char op = (disp < 0) ? '-' : '+';
			unsigned short abs_disp = (disp < 0) ? -(unsigned short)disp : disp;
			if (d)
				printf("%s %s, [%s %c %d]\n", inst, rfe[8 * w + reg], mfe[r_m], op, abs_disp);
			else
				printf("%s [%s %c %d], %s\n", inst,  mfe[r_m], op, abs_disp, rfe[8 * w + reg]);
		}break;
		case 0b11:
		{
			if (d)
				printf("%s %s, %s\n", inst, rfe[8 * w + reg], rfe[8 * w + r_m]);
			else
				printf("%s %s, %s\n", inst, rfe[8 * w + r_m], rfe[8 * w + reg]);
		}break;
	}
	return 0;
}

int add_sub_cmp_1(int fd, unsigned char byte_1)
{
	unsigned char s		= (byte_1 >> 1) & 0b1;
	unsigned char w		= (byte_1) & 0b1;

	if (_read(fd, &byte_1, 1) < 0)
		return -1;

	unsigned char mod	= (byte_1 >> 6) & 0b11;
	unsigned char type	= (byte_1 >> 3) & 0b111;
	unsigned char r_m 	= (byte_1) & 0b111;

	char *inst;
	if (type == 0b000)
		inst = "add";
	else if (type == 0b101)
		inst = "sub";
	else if (type == 0b111)
		inst = "cmp";
	char *size = (w) ? "word" : "byte";
	switch (mod)
	{
		case 0b00:
		{
			if (r_m == 0b110)
			{
				unsigned short addr;
				if (_read(fd, &addr, 2) < 0)
					return -1;
				printf("%s %s [%d], ", inst, size, addr);
			}
			else
				printf("%s %s [%s], ", inst, size, mfe[r_m]);
			short data = 0;
			if (s)
			{
				if (_read(fd, &data, 1) < 0)
					return -1;
				data = (char)data;
			}
			else
			{
				if (_read(fd, &data, 1 + w) < 0)
					return -1;
			}
			printf("%d\n", data);
		}break;
		case 0b01:
		case 0b10:
		{
			short disp = 0;
			short data = 0;
			if (_read(fd, &disp, mod) < 0)
				return -1;
			if (s)
			{
				if (_read(fd, &data, 1) < 0)
					return -1;
				data = (char)data;
			}
			else
				if (_read(fd, &data, 1 + w) < 0)
					return -1;
			char op = (disp < 0) ? '-' : '+';
			unsigned short abs_disp = (disp < 0) ? -(unsigned short)disp : disp;
			printf("%s %s [%s %c %d], %d\n", inst, size, mfe[r_m], op, abs_disp, data);

		}break;
		case 0b11:
		{
			short data = 0;
			if (s)
			{
				if (_read(fd, &data, 1) < 0)
					return -1;
				data = (char)data;
			}
			else
				if (_read(fd, &data, 1 + w) < 0)
					return -1;
			printf("%s %s, %d\n", inst, rfe[8 * w + r_m], data);
		}break;
	}
	return 0;
}

int add_sub_cmp_2(int fd, unsigned char byte_1)
{
	unsigned char type = (byte_1 >> 3) & 0b111;
	unsigned char w = byte_1 & 0b1;

	char *inst;
	if (type == 0b00000)
		inst = "add";
	else if (type == 0b00101)
		inst = "sub";
	else if (type == 0b00111)
		inst = "cmp";

	short data = 0;
	if (_read(fd, &data, 1 + w) < 0)
		return -1;
	if (!w)
		data = (char)data;
	printf("%s %s, %d\n", inst, rfe[8 * w], data);
	return 0;
}
