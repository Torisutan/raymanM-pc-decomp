#pragma once

#include <stdint.h>

struct tdstBlockInfoPriv_;

extern unsigned int *MMG_PC_g_p_ulMMGTable;

extern unsigned char g_ucErmNbOfModule;
#define g_p_ucErmNbOfModule (&g_ucErmNbOfModule)

struct tdstBlockInfo_;
extern struct tdstBlockInfo_ MMG_g_stGmtPalBlockInfo;
#define MMG_g_p_GmtPalBlockInfo (&MMG_g_stGmtPalBlockInfo)

#undef EXTERN
#if !defined(D_MMG_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN uint8_t *g_p_d_stCurrentModeInfo;

EXTERN unsigned int g_ucMMGTableSize;
EXTERN unsigned int g_ul113f0;
EXTERN int SNA_g_bLoadListsSorted;
EXTERN unsigned long SNA_g_ulGptHeaderScratch;

extern unsigned char g_ucMmgModuleId;

#undef EXTERN
#if !defined(D_MMG_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN void * MMG_PC_g_pvInitResume;
EXTERN void * MMG_PC_g_pvInitExit;
EXTERN void * MMG_PC_g_pvFindCdRomResume;
EXTERN void * MMG_PC_g_pvFindCdRomExit;
EXTERN void * SNA_g_pErrorFrame1;
EXTERN void * SNA_g_pErrorFrame2;
EXTERN void * SNA_g_pGptErrorFrame1;
EXTERN void * SNA_g_pGptErrorFrame2;
EXTERN void * SNA_g_pOpenErrorFrame1;
EXTERN void * SNA_g_pOpenErrorFrame2;
EXTERN struct SNA_PC_tdstRelocSlot_ * SNA_g_pRelocCursor;
EXTERN struct SNA_PC_tdstRelocSlot_ * SNA_g_pRelocCursorEnd;

EXTERN unsigned int MMG_g_ulLCGState;

unsigned int __cdecl MMG_PC_fn_ulStepLcgState(void);

EXTERN unsigned long MMG_PC_g_ulPsapiLoaded;

EXTERN int SNA_g_lProtectionGate;

typedef struct MMG_PC_tdstImport_
{
    unsigned long ulKey;
    unsigned char ucNameLen;
    char a_cName[0x2B];
    unsigned long ulPtrXorKey;
    unsigned long ulModule;
    unsigned long a_ulImporter[5];
} MMG_PC_tdstImport;

#define MMG_PC_C_ImpGetModuleHandleA        0
#define MMG_PC_C_ImpFlushInstructionCache   1
#define MMG_PC_C_ImpGetCurrentProcess       2
#define MMG_PC_C_ImpGetDriveTypeA           15
#define MMG_PC_C_ImpGetVolumeInformationA   16
#define MMG_PC_C_ImpCreateFileA             8
#define MMG_PC_C_ImpReadFile                10
#define MMG_PC_C_ImpCloseHandle             11
#define MMG_PC_C_ImpSetFilePointer          12
#define MMG_PC_C_ImpGetLogicalDrives        35
#define MMG_PC_C_NbImport                   36

extern MMG_PC_tdstImport MMG_PC_g_a_stImport[MMG_PC_C_NbImport + 1];

#pragma pack(push, 1)
typedef struct MMG_PC_tdstModule_
{
    unsigned long ulKey;
    unsigned char ucNameLen;
    char a_cName[40];
} MMG_PC_tdstModule;
#pragma pack(pop)

#define MMG_PC_C_NbModule   7
extern char MMG_PC_g_a_szModule[MMG_PC_C_NbModule + 1][sizeof(MMG_PC_tdstModule)];
#define MMG_PC_M_p_stModule(i)  ((MMG_PC_tdstModule *)MMG_PC_g_a_szModule[i])

#define MMG_PC_M_ulImportAddress(i)                                       \
    (MMG_PC_g_a_stImport[i].ulKey                                         \
     ^ *(volatile unsigned long *)&MMG_PC_g_a_stImport[i].ulPtrXorKey)

typedef union MMG_PC_tduLcgPool_
{
    unsigned int a_ulWord[0x119];
    unsigned char a_ucCode[0x464];
} MMG_PC_tduLcgPool;
extern MMG_PC_tduLcgPool MMG_PC_g_uLcgPool;
#define MMG_PC_C_PoolSize       0x464
#define MMG_PC_C_PoolSlots      0x455
#define MMG_PC_C_StubSize       15

#define MMG_PC_M_vStepLcg()                                                                    \
    {                                                                                          \
        unsigned int ulS_ = MMG_g_ulLCGState ^ 0x75bd924u;                                     \
        MMG_g_ulLCGState = ulS_ * 0x41a7u + (unsigned int)((int)ulS_ / 0x1f31d * -0x7fffffff); \
        if ((int)MMG_g_ulLCGState < 0)                                                         \
            MMG_g_ulLCGState += 0x7fffffffu;                                                   \
    }

#define MMG_PC_M_vWriteStub(p, i, ucOp1, ucOp2)                                   \
    {                                                                             \
        (p)[0] = 0xA1;                                                            \
        *(unsigned long **)((p) + 1) = &MMG_PC_g_a_stImport[i].ulPtrXorKey;   \
        (p)[5] = 0x33;                                                            \
        (p)[6] = 0x05;                                                            \
        *(unsigned long **)((p) + 7) = &MMG_PC_g_a_stImport[i].ulKey;   \
        (p)[11] = (ucOp1);                                                        \
        (p)[12] = (ucOp2);                                                        \
    }

#define MMG_PC_M_vFlushPool(hProcess)                                                            \
    {                                                                                            \
        (hProcess) = ((void *(__stdcall *)(void))   \
                          MMG_PC_M_ulImportAddress(MMG_PC_C_ImpGetCurrentProcess))();            \
        ((int (__stdcall *)(void *, const void *, unsigned long))                                \
             MMG_PC_M_ulImportAddress(MMG_PC_C_ImpFlushInstructionCache))(                       \
            (hProcess), &MMG_PC_g_uLcgPool, MMG_PC_C_PoolSize);                          \
    }
