#ifndef BITSTREAM_H
#define BITSTREAM_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct
{ unsigned char* ptr; /* pointeur sur l’octet courant */
size_t cap; /* capacité en lecture/écriture */
} BitStream;

typedef unsigned char uchar;


size_t pushbits(uchar src, size_t nbit, BitStream* dst);
size_t pullbits(BitStream* src, uchar* dst, size_t nbit);
size_t encode(uchar* dst, uchar* src, size_t len);
#endif