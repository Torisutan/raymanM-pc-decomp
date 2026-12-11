#ifndef SAI_CODEC_H
#define SAI_CODEC_H

#include <stdio.h>

typedef struct bit_file {
    FILE          *file;
    unsigned char  mask;
    int            rack;
    int            pacifier_counter;
} BIT_FILE;

extern unsigned char SAI_PC_g_ucCodecModuleId;

void SAI_PC_fn_vInitCodecErrMsg(void);

void SAI_PC_fn_vEncodeFile(char *src, char *dst, char mode);
unsigned char SAI_PC_fn_bDecodeFile(char *src, char *dst, char mode);

#define INDEX_BIT_COUNT      12
#define LENGTH_BIT_COUNT     4
#define WINDOW_SIZE          ( 1 << INDEX_BIT_COUNT )
#define RAW_LOOK_AHEAD_SIZE  ( 1 << LENGTH_BIT_COUNT )
#define BREAK_EVEN           1
#define LOOK_AHEAD_SIZE      ( RAW_LOOK_AHEAD_SIZE + BREAK_EVEN )
#define TREE_ROOT            WINDOW_SIZE
#define END_OF_STREAM        0
#define UNUSED               0
#define MOD_WINDOW( a )      ( ( a ) & ( WINDOW_SIZE - 1 ) )

typedef struct SAI_tdstLZSSNode {
    int parent;
    int smaller_child;
    int larger_child;
} SAI_tdstLZSSNode;

extern unsigned char window[WINDOW_SIZE];
extern SAI_tdstLZSSNode tree[WINDOW_SIZE + 1];

extern unsigned char SAI_PC_g_ucScrambleKey;
extern char SAI_PC_g_cEndOfStream;
extern int  SAI_PC_g_lNbScrambledBytes;
extern int  SAI_PC_g_lDataLength;
extern char SAI_PC_g_a256_a8_cBlockDictionary[256][8];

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
extern char SAI_PC_g_a8_cCurrentBlock[8];
void SAI_PC_fn_vEncodeBlockDictionary(FILE *in, FILE *out);
void SAI_PC_fn_vDecodeBlockDictionary(FILE *in, FILE *out);

void InitTree(int r);
void ContractNode(int old_node, int new_node);
void ReplaceNode(int old_node, int new_node);
int  FindNextNode(int node);
void DeleteString(int p);
int  AddString(int new_node, int *match_position);
void CompressFile(FILE *input, BIT_FILE *output);
void ExpandFile(BIT_FILE *input, FILE *output);

BIT_FILE     *OpenOutputBitFile(char *name);
BIT_FILE     *OpenInputBitFile(char *name);
void          CloseOutputBitFile(BIT_FILE *bit_file);
void          CloseInputBitFile(BIT_FILE *bit_file);
void          OutputBit(BIT_FILE *bit_file, int bit);
void          OutputBits(BIT_FILE *bit_file, unsigned long code, int count);
int           InputBit(BIT_FILE *bit_file);
unsigned long InputBits(BIT_FILE *bit_file, int bit_count);

#endif
