#include <stdio.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

static inline int32_t get32( const uint8_t *c)
{
	int32_t ui = 0;

	ui += (*c++ << 24);
	ui += (*c++ << 16);
	ui += (*c++ <<  8);
	ui += (*c++ <<  0);

	return ui;
}

static inline int16_t get16( const uint8_t *c)
{
	int16_t ui = 0;

	ui += (*c++ <<  8);
	ui += (*c++ <<  0);

	return ui;
}

int main(int argc, char **argv)
{
	if( argc < 3 ) {
		fprintf(stderr, "la <infile.bin> <outfile.bin>\n");
		return 1;
	}

	struct stat st;
	stat(argv[1], &st);
	uint32_t fsize = st.st_size;

	printf("file size %d\n", fsize);

	FILE *file = fopen(argv[1], "rb");
	uint8_t *data = malloc(fsize);
	fread(data, fsize, 1, file);
	fclose(file);

	uint8_t *d = data;
	// skip "DATA      " and byte 11
	d += 10 + 1;
	int ver = *d; d++;
	printf("vers %d\n", ver);

	int size = get32(d); d += 4;
	int id   = get32(d); d += 4;
	int rev  = get32(d); d += 4;
	int pair = get32(d); d += 4;
	int aid  = get32(d); d += 4;
	printf("size %d\n", size);
	printf("in   %d\n", id);
	printf("rev  %d\n", rev);
	printf("pair %d\n", pair);
	printf("a_id %d\n", aid);
	printf("@ %d\n", d - data);

	// Analyzer 1
	int mode = get32(d); d += 4;
	int pods = get32(d); d += 4;
	printf("mode %d\n", mode);
	printf("pods %08X\n", pods);

	int mstr = get32(d); d += 4;
	int mem  = get32(d); d += 4;
	d += 4;
	uint32_t pshi = get32(d); d += 4;
	uint32_t pslo = get32(d); d += 4;
	printf("mstr %d\n", mstr);
	printf("mem  %d\n", mem);
	printf("pshi %08X\n", pshi);
	printf("pslo %08X\n", pslo);

	uint32_t ttyp = get32(d); d += 4;
	uint32_t tohi = get32(d); d += 4;
	uint32_t tolo = get32(d); d += 4;
	printf("ttyp %d\n", ttyp);
	printf("tohi %08X\n", tohi);
	printf("tolo %08X\n", tolo);
	d +=30;
	printf("@ %d\n", d - data);

	// skip analyzer 2
	d +=70;
	printf("@ %d\n", d - data);

	d += 56;  // bytes 173 through 228 are unused.
	int i;
	int rows = 0;
	for(i=0; i < 8;i++) {
		int r = get32(d); d += 4;
		printf("[%d ] rows %d\n", 8 - i, r);
		if(r > rows) rows = r;
	}
	printf("rows  %d\n", rows);
	printf("@ %d\n", d - data);

	d+= 88;	// 88 bytes - The trace point location for each pod
	printf("@ %d\n", d - data);

	d += 234; // 349 234 bytes - Unused

	int year = get16(d) + 1990; d+= 2;
	int mon  = *d; d += 1;
	int day  = *d; d += 1;
	int dayw = *d; d += 1;
	int hour = *d; d += 1;
	int min  = *d; d += 1;
	int sec  = *d; d += 1;

	printf("%02d.%02d.%4d [%d] %02d:%02d:%02d\n", day, mon, year, dayw, hour, min, sec);
	printf("@ %d\n", d - data);
	printf("parsing data...\n");

	// Model	Clock Pod Bytes Data Bytes Total Bytes Per Row
	// 1672G        4 bytes    	 8 bytes   12 bytes
	// 1670G,71E    4 bytes   	16 bytes   20 bytes

	FILE *out = fopen(argv[2], "wb");
	for(i=0; i < rows;i++) {
//printf("[%7d]  ", i);
		fwrite(d + 11, 1, 1, out);
		fwrite(d + 10, 1, 1, out);
		d += 12;
	}
	fclose(out);
	printf("@ %d\n", d - data);

	return 0;
}
