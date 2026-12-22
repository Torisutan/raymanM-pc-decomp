#ifndef MMG_SPECIF_PC_SNARELOC_H
#define MMG_SPECIF_PC_SNARELOC_H
#include "MMG/Specif/PC_Init.h"

typedef union SNA_PC_tduLoadKey_
{
    unsigned char a_ucByte[4];
    unsigned long ulKey;
} SNA_PC_tduLoadKey;

extern SNA_PC_tduLoadKey SNA_PC_g_uLoadKey;

#define SNA_PC_g_ucNextRelocationTableKind  (SNA_PC_g_uLoadKey.a_ucByte[1])

typedef struct SNA_tdstFixInfo_
{
    unsigned int  *p_ulFixInfo;
    int            lFixInfoAnchor1;
    int            lFixInfoAnchor2;
    int            lFixInfoAnchor3;
    unsigned long  ulNbFixObject;
    unsigned long  a_ulFixObject[20];
} SNA_tdstFixInfo;

typedef struct SNA_PC_tdstRelocSlot_
{
    unsigned long ulValue;
    unsigned char ucModule;
    unsigned char ucBlock;
    unsigned char a2_ucPad[2];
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

#define SNA_PC_M_vRekeyRelocationTable()                                                         \
    {                                                                                            \
        int lStep_;    \
        SNA_g_ucNextRelocationTableToLoad = (unsigned char)(g_stEngineStructure.ucNumberOfLevels \
            - SNA_g_ucNextRelocationTableToLoad - SNA_PC_g_ucNextRelocationTableKind);           \
        SNA_PC_g_ucNextRelocationTableKind = (unsigned char)(4 - SNA_PC_g_ucNextRelocationTableKind); \
        MMG_PC_M_vStepLcg();                                                                   \
        lStep_ = (int)MMG_g_ulLCGState % 5 + 1;                                                  \
        GAM_PC_g_ucAlwaysSpawnCounter = (unsigned char)(GAM_PC_g_ucAlwaysSpawnCounter + lStep_); \
        if (SNA_g_PTCRelocationTable != NULL)                                                           \
            SNA_fn_pFreeRelocationTable(SNA_g_PTCRelocationTable);                                             \
        SNA_g_PTCRelocationTable = NULL;                                                                \
        SNA_g_PTCRelocationTable = SNA_fn_pLoadRelocationTable();                                       \
    }

#define SNA_C_lMaxLoadedTables  20

extern unsigned long SNA_g_dwNumberOfRelocationTableLoaded;

extern unsigned long SNA_g_a_dwProtectKeyRelocationTableLoaded[SNA_C_lMaxLoadedTables];

extern unsigned long SNA_PC_g_a_ulTableKey[SNA_C_lMaxLoadedTables];

typedef struct tdstModuleBloc_
{
    unsigned char *p_ucModuleId;
    unsigned char  ucBlockId;
} tdstModuleBloc;

unsigned char __cdecl SNA_fn_bBigFileUsed(void);

void          __cdecl SNA_PC_vVerifyCdLevelsFile(void);

#define SNA_g_ucNextRelocationTableToLoad   (SNA_PC_g_uLoadKey.a_ucByte[0])

void __cdecl SNA_fn_vRelocateTexturePointer(unsigned long *_p_ulSlot);

void __cdecl SNA_fn_vCloseGlobalTextureFile(void);

void __cdecl SNA_fn_xReadOpenGlobalTextureFile(void);

unsigned char __cdecl SNA_fn_ucGetLevelID(char *szName);

void          __cdecl SNA_fn_vSetLoadDscType(unsigned char ucValue);

unsigned char __cdecl SNA_fn_ucGetLoadDscType(void);

void          __cdecl SNA_fn_vSetLoadType(unsigned char ucValue);

void          __cdecl SNA_fn_vSetSaveLoadLevel(void);

void          SNA_fn_vSetSaveLoadFix(void);

void          __cdecl SNA_fn_vReadAndUpdateSoundPointers(char *_szPath);

void          __cdecl SNA_fn_xReadOpenSoundTableFile(char *_szPath);

void          __cdecl SNA_fn_vCloseGlobalPointersFile(void);

void          __cdecl SNA_fn_vReadArrayWithoutPointerFromGlobalPointersFile(void *_p_vBuffer, int _iCount,
                                           unsigned int _uiElemSize);

void          __cdecl SNA_fn_vReadArrayFromGlobalPointersFile(int *_p_iBuffer, int _iCount,
                                                   unsigned int _uiElemSize);

void          __cdecl SNA_fn_vReadStructureFromGlobalPointersFile(int *_p_iBuffer,
                                                   unsigned int _uiBytes);

unsigned long __cdecl SNA_fn_vReadPointerFromGlobalPointersFile(void);

void          __cdecl SNA_fn_xReadOpenGlobalPointersFile(char *_szPath);

void          __cdecl SNA_fn_vReadBlockInGlobalPointersFile(void *_p_vBuffer,
                                             unsigned long _dwBytes);

int           __cdecl SNA_fn_bReadAllMemoryBlocks(char *_szFile);

unsigned char __cdecl SNA_fn_bGetHandleToRelocationTable(void *_p_stFile);

SNA_PC_tdstGptTable *__cdecl SNA_fn_pLoadRelocationTable(void);

void          __cdecl SNA_fn_pFreeRelocationTable(SNA_PC_tdstGptTable *_p_stGpt);

void          __cdecl SNA_fn_vInitArrays(void);

unsigned long __cdecl SNA_fn_bLoadThisModuleBloc(unsigned char _ucModuleId,
                                                unsigned char _ucBlockId);

void          __cdecl SNA_fn_vSortAnArray(tdstModuleBloc *_p_stArray,
                                           unsigned long _ulSize);

extern SNA_PC_tdstGptTable *SNA_g_PTCRelocationTable;

extern SNA_tdstFixInfo SNA_g_stFixInfo;

extern unsigned char  g_bSaveLoadFix;

#endif
