#if !defined(__LZSS2_H__)
#define __LZSS2_H__
#include "CMP/Specif/PC_BitIO.h"

#define INDEX_BIT_COUNT      12
#define LENGTH_BIT_COUNT     4
#define WINDOW_SIZE          ( 1 << INDEX_BIT_COUNT )
#define RAW_LOOK_AHEAD_SIZE  ( 1 << LENGTH_BIT_COUNT )
#define BREAK_EVEN           ( ( 1 + INDEX_BIT_COUNT + LENGTH_BIT_COUNT ) / 9 )
#define LOOK_AHEAD_SIZE      ( RAW_LOOK_AHEAD_SIZE + BREAK_EVEN )
#define TREE_ROOT            WINDOW_SIZE
#define END_OF_STREAM        0
#define UNUSED               0
#define MOD_WINDOW( a )      ( ( a ) & ( WINDOW_SIZE - 1 ) )

void InitTree(int r);

void ContractNode(int old_node, int new_node);

void ReplaceNode(int old_node, int new_node);

int  FindNextNode(int node);

void DeleteString(int p);

int  AddString(int new_node, int *match_position);

void CompressFile(FILE *input, BIT_FILE *output);

void ExpandFile(BIT_FILE *input, FILE *output);

#endif
