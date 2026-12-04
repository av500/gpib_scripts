#include <stdio.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

// POD1 assignment:
// 15 14 13 12 11 10 09 08 07 06 05 04 03 02 01 00
// ** ** ** ** ** ** HS VS B3 B2 B1 B0 A3 A2 A1 A0

static uint8_t *hs;
static uint8_t *vs;
static uint8_t *db;
static uint8_t *da;

static uint16_t pal[8];

static int width  = 512;
static int w_mul  = 2;
static int height = 400;
static int h_mul  = 2;

void write_line(FILE *f, char *line)
{
	fwrite(line, strlen(line), 1, f);
}

void get_palette(int pos)
{
	printf("GET PALETTE %7d\n", pos);
	int i;
	for(i = 0; i < 8; i++) {
		uint16_t col = da[pos] << 12 | db[pos] << 8 | da[pos + 1] << 4 | db[pos + 1];
		printf("\t\t\t\t%7d col %04X\n", pos, col);
		pal[i] = col;
		pos += 2;
	}
}

void get_line(FILE *ppm, int pos)
{
//printf("GET LINE %7d\n", pos);
	int i;
	for(i = 0; i < width; i++) {
		uint16_t pa = pal[da[pos]];
		uint16_t pb = pal[db[pos]];
//		printf("\t\t\t\t%7d  A %X  col %04X\n", pos, da[pos], pixel);
		pos ++;
		char line[128];
		sprintf(line, "%d %d %d ", (pa & 0x0F00) >> 8, (pa & 0x00F0) >> 4, (pa & 0x000F) >> 0);
		write_line(ppm, line);
		if(w_mul == 2) {
			sprintf(line, "%d %d %d ", (pb & 0x0F00) >> 8, (pb & 0x00F0) >> 4, (pb & 0x000F) >> 0);
			write_line(ppm, line);
		}
	}
	write_line(ppm, "\n");
}

int main(int argc, char **argv)
{
	if( argc < 3 ) {
		fprintf(stderr, "screen_dump <file.bin> <file.ppm>\n");
		return 1;
	}

	struct stat st;
	stat(argv[1], &st);
	uint32_t fsize = st.st_size;

printf("size %d\n", fsize);

	FILE *file = fopen(argv[1], "rb");
	FILE *ppm  = fopen(argv[2], "w");

	write_line(ppm, "P3\n");

	char line[128];
	sprintf(line, "%d %d \n", width * w_mul, height * h_mul);
	write_line(ppm, line);
	write_line(ppm, "15\n");

	uint16_t *data = malloc(fsize * 2);
	hs = malloc(fsize);
	vs = malloc(fsize);
	db = malloc(fsize);
	da = malloc(fsize);

	fread(data, fsize, 1, file);
	fclose(file);

	int rows = fsize / 2;
printf("rows %d\n", rows);

	int i;
	for(i = 0; i < rows; i++) {
		uint16_t row = data[i];
		int _hs = (row & 0x0200) >> 9;
		int _vs = (row & 0x0100) >> 8;
		int _db = (row & 0x00F0) >> 4;
		int _da = (row & 0x000F) >> 0;
		hs[i] = _hs;
		vs[i] = _vs;
		db[i] = _db;
		da[i] = _da;
//		printf("%7d  %04X  v%d  h %d  A %X  B %X\n", i, row, vs[i], hs[i], da[i], db[i]);
	}

	int pos = 0;

	int old_vs  = 0;
	int last_vs = 0;
	int old_hs  = 0;
	int last_hs = 0;
	int lines   = 0;
	while(pos < rows) {
//printf("\t\t\t\t%7d  v%d  h %d  A %X  B %X\n", pos, vs[pos], hs[pos], da[pos], db[pos]);
		if(!old_vs & vs[pos]) {
printf("VS at %7d  diff %d  lines %d\n", pos, pos - last_vs, lines);
			old_vs  = vs[pos];
			last_vs = pos;
			if(lines) {
				break;
			}
			lines = 0;
		} else if(old_vs & !vs[pos] ) {
//printf("!VS at %7d\n", pos);
			old_vs = vs[pos];
		}
		if(!old_hs & hs[pos]) {
if(!lines) printf("HS at %7d  diff %d  line %d\n", pos, pos - last_hs, lines);
			old_hs  = hs[pos];
			last_hs = pos;

			if(lines == 0) {
				get_palette(pos);
			} else {
				get_line(ppm, pos);
				if(h_mul == 2) {
					get_line(ppm, pos);
				}
			}
			lines ++;
		} else if(old_hs & !hs[pos] ) {
//printf("!HS at %7d\n", pos);
			old_hs = hs[pos];
		}
		pos ++;
	}

	fclose(ppm);

	return 0;
}