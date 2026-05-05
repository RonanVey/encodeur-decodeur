#include "bitstream.h"



size_t pushbits(uchar src, size_t nbit, BitStream* dst){
    size_t w = 0;
    while (nbit > 0) {

  
        if (nbit <= dst->cap) {

            dst->cap -= nbit;
            uchar masque = (1 << nbit) - 1;
            uchar bit = src & masque; 
            *dst->ptr |= bit << dst->cap;

            w += nbit;
            nbit = 0;
        }
        else {
            
            size_t bit_ecrire = dst->cap; 
            size_t decalage = nbit - bit_ecrire;
            uchar pgauche = src >> decalage;    
            uchar masque = (1 << bit_ecrire) - 1;
            uchar bit = pgauche & masque;
            *dst->ptr |= bit; 

            w += bit_ecrire;
            nbit -= bit_ecrire;

    
            dst->ptr++;
            *dst->ptr = 0;
            dst->cap = 8;

          
            src &= (1 << nbit) - 1;
        }
    }
    return w;
}
size_t pullbits(BitStream* src, uchar* dst, size_t nbit)
{
    size_t read = 0;
    *dst = 0;

    while (nbit > 0) {

        if (nbit <= src->cap) {

            src->cap -= nbit;
            uchar decalage = *src->ptr >> src->cap;
            uchar masque = (1 << nbit) - 1; 
            uchar bit = decalage & masque;
            *dst = (*dst << nbit) | bit;

            read += nbit;
            nbit = 0;
        }

     
        else {
            size_t bit_lire = src->cap;   

            uchar masque = (1 << bit_lire) - 1; 
            uchar bit = *src->ptr & masque;  
            *dst = (*dst << bit_lire) | bit;
            read += bit_lire;
            nbit -= bit_lire;

            src->ptr++;
            src->cap = 8;
        }
    }

    return read;
}