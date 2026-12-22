#ifndef CMP_SPECIF_PC_DIFF_H
#define CMP_SPECIF_PC_DIFF_H

extern unsigned char SAI_PC_g_ucScrambleKey;

extern char SAI_PC_g_cEndOfStream;

extern int  SAI_PC_g_lNbScrambledBytes;

extern int  SAI_PC_g_lDataLength;

typedef struct SAI_PC_tdstBlockBuffer_
{
    char a_cDictionary[256 * 8];
    char a8_cCurrentBlock[8];
} SAI_PC_tdstBlockBuffer;

extern SAI_PC_tdstBlockBuffer SAI_PC_g_stBlockBuffer;

extern signed char SAI_PC_g_cChecksum;

unsigned char SAI_PC_fn_ucReverseBits(unsigned char v);

unsigned char SAI_PC_fn_ucReadScrambledByte(FILE *f);

void SAI_PC_fn_vWriteScrambledByteAtStart(unsigned char b, FILE *f);

unsigned long SAI_PC_fn_ulReadScrambledLong(FILE *f);

void SAI_PC_fn_vWriteScrambledLong(unsigned long v, FILE *f);

int  SAI_PC_fn_lCountedGetc(FILE *f);

int  SAI_PC_fn_lScrambledPutc(int v, FILE *f);

int  SAI_PC_fn_lScrambledGetc(FILE *f);

int  SAI_PC_fn_lCountedPutc(int c, FILE *f);

void SAI_PC_fn_vResetBlockDictionary(void);

void SAI_PC_fn_vEncodeBlockDictionary(FILE *in, FILE *out);

void SAI_PC_fn_vDecodeBlockDictionary(FILE *in, FILE *out);

#endif
