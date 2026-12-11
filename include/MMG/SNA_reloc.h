#pragma once

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char  SNA_PC_g_bSaveLoadFix;

typedef union SNA_PC_tduLoadKey_
{
    unsigned char a_ucByte[4];
    unsigned long ulKey;
} SNA_PC_tduLoadKey;
extern SNA_PC_tduLoadKey SNA_PC_g_uLoadKey;
#define SNA_g_ucNextRelocationTableToLoad   (SNA_PC_g_uLoadKey.a_ucByte[0])
#define SNA_PC_g_ucNextRelocationTableKind  (SNA_PC_g_uLoadKey.a_ucByte[1])

typedef struct SNA_PC_tdstRelocSlot_
{
    unsigned long ulValue;
    unsigned char ucModule;
    unsigned char ucBlock;
    unsigned char a2_uc_pc_Pad[2];
} SNA_PC_tdstRelocSlot;
typedef struct SNA_PC_tdstGptRecord_
{
    unsigned char         ucModule;
    unsigned char         ucBlock;
    unsigned long         ulNbSlots;
    SNA_PC_tdstRelocSlot *d_stSlot;
} SNA_PC_tdstGptRecord;
typedef struct SNA_PC_tdstGptTable_
{
    SNA_PC_tdstGptRecord *d_stRecord;
    unsigned char         ucNbRecords;
} SNA_PC_tdstGptTable;

extern SNA_PC_tdstGptTable *SNA_g_pGptContext;

#define SNA_C_lMaxLoadedTables  20
extern unsigned long SNA_g_ulTableIndex;
extern unsigned long SNA_PC_g_a_ulTableState[SNA_C_lMaxLoadedTables];
extern unsigned long SNA_PC_g_a_ulTableKey[SNA_C_lMaxLoadedTables];

typedef struct SNA_tdstLoadListEntry_
{
    unsigned char *p_ucModuleId;
    long           lBlockId;
} SNA_tdstLoadListEntry;

void          __cdecl SNA_PC_vSortLoadList(SNA_tdstLoadListEntry *_p_stList,
                                           int _iCount);
unsigned long __cdecl SNA_PC_bIsBlockInLoadList(unsigned char _ucModuleId,
                                                char _cBlockId);
void          __cdecl SNA_PC_vInitLoadLists(void);
void          __cdecl SNA_PC_vFreeGptTable(SNA_PC_tdstGptTable *_p_stGpt);
SNA_PC_tdstGptTable *__cdecl SNA_fn_pLoadRelocationTable(void);
unsigned char __cdecl SNA_fn_bGetHandleToRelocationTable(void *_p_stFile);
int           __cdecl SNA_fn_bReadAllMemoryBlocks(char *_szFile);

void          __cdecl SNA_PC_vRawReadGptFile(void *_p_vBuffer,
                                             unsigned long _dwBytes);
void          __cdecl SNA_PC_vOpenGptFile(char *_szPath);
unsigned long __cdecl SNA_PC_ulReadAndRelocateLong(void);
void          __cdecl SNA_PC_vReadAndRelocateBlock(int *_p_iBuffer,
                                                   unsigned int _uiBytes);
void          __cdecl SNA_PC_vReadAndRelocateArray(int *_p_iBuffer, int _iCount,
                                                   unsigned int _uiElemSize);
void          __cdecl SNA_PC_vReadRawArray(void *_p_vBuffer, int _iCount,
                                           unsigned int _uiElemSize);
void          __cdecl SNA_PC_vCloseGptFile(void);
void          __cdecl SNA_PC_vOpenSndFile(char *_szPath);
void          __cdecl SNA_PC_vReadAndRelocateSnd(char *_szPath);

void          SNA_PC_fn_vSetSaveLoadFix(void);
void          __cdecl SNA_PC_fn_vSetSaveLoadLevel(void);

void          __cdecl SNA_PC_fn_vSetLoadType(unsigned char ucValue);

unsigned char __cdecl SNA_PC_fn_ucGetLoadDscType(void);
void          __cdecl SNA_PC_fn_vSetLoadDscType(unsigned char ucValue);

unsigned char __cdecl SNA_PC_fn_bProtectionGate(void);

void          __cdecl SNA_PC_vVerifyCdLevelsFile(void);

#ifdef __cplusplus
}
#endif
