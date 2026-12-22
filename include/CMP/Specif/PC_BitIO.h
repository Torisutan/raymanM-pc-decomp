#ifndef CMP_SPECIF_PC_BITIO_H
#define CMP_SPECIF_PC_BITIO_H
#include <stdio.h>

typedef struct bit_file {
    FILE          *file;
    unsigned char  mask;
    int            rack;
    int            pacifier_counter;
} BIT_FILE;

BIT_FILE     *OpenOutputBitFile(char *name);

BIT_FILE     *OpenInputBitFile(char *name);

void          CloseOutputBitFile(BIT_FILE *bit_file);

void          CloseInputBitFile(BIT_FILE *bit_file);

#endif
