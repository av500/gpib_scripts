#ifndef _DUMP_H_
#define _DUMP_H_

//#include "dump.h"

void dump_line( const unsigned char *buf, int size, int max)
{
	int j;
	for ( j = 0; j < max; j++ ) {
		if ( j < size )
			printf("%02X", buf[j] );
		else
			printf("  ");
		if ( ( ( j - 3 ) % 4 ) == 0 ) {
			printf("|");
		} else {
			printf(" ");
		}
	}

	char *c;
	char printable[] = "abcdefghijklmnopqrstuvwxyz!/\\\"#$%&'()*?+,-=|[]ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:^._<>{} ";
	printf(" |");
	for ( j = 0; j < max; j++ ) {
		c = printable;
		while ( *c != ' ' ) {
			if (*c == buf[j] ) {
				break;
			}
			c++;
		}
		if ( j < size )
			printf("%c", *c );
		else
			printf(" ");
	}
	printf("|");
	printf("\r\n");
}

void dump( const unsigned char *buf , int size)
{
	int i = 0;

	while( i < size ) {
/*
		if ((i % 512) == 0) {
			printf("\r\n[%08X] 00 01 02 03|04 05 06 07|08 09 0A 0B|0C 0D 0E 0F\r\n", (buf + i) );
			printf("           -----------+-----------+-----------+-----------\r\n" );
		}
*/
		printf("    [%04X] ", i );
		dump_line( buf + i, ((size - i) < 16) ? size - i : 16, 16 );
		i += 16;
	}
	printf("\r\n\r\n");
}

#endif
