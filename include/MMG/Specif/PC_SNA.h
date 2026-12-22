#ifndef MMG_SPECIF_PC_SNA_H
#define MMG_SPECIF_PC_SNA_H
#include <stddef.h>

typedef unsigned char (__cdecl *SNA_PC_tdpfnRawRead)(void *_p_vBuffer, size_t _ulBytes,
                                                     void *_p_stFile);

typedef struct SNA_PC_tdstStream_
{
    void                *hFile;
    unsigned long        ulValid;
    union
    {
        unsigned long    ulWord;
        unsigned char    a_ucByte[4];
    }                    uCarry;
    unsigned char        ucCarryUsed;
    unsigned long        ulChecksum;
    union
    {
        unsigned long    ulState;
        unsigned char    a_ucByte[4];
    }                    uKey;
    unsigned char        ucFlags;
    unsigned long        ulZeroedWithKey;
    unsigned long        ulZeroedOnInit;
    SNA_PC_tdpfnRawRead  pfn_bRawRead;
    SNA_PC_tdpfnRawRead  pfn_bRawReadPlain;
} SNA_PC_tdstStream;

#define SNA_PC_C_ulStreamSeed   0x6AB5CC79UL

#define SNA_PC_C_ulSinusReadSize 0x200

unsigned long __cdecl SNA_fn_bFseek(void *_p_stFile, long _lDistance,
                                    int _iOrigin);

unsigned char __cdecl SNA_fn_bReadAndDecryptFromFile(void *_p_vBuffer, size_t _ulBytes,
                                            void *_p_stFile);

unsigned char __cdecl SNA_fn_bReadFromFile(void *_p_vBuffer, size_t _ulBytes,
                                           void *_p_stFile);

unsigned char __cdecl SNA_fn_bFClose(void *_p_stFile);

unsigned char __cdecl SNA_fn_bFOpen(const char *_szPath, char _cMode,
                                       unsigned char _ucFlags,
                                       void *_p_stFile);

void          __cdecl SNA_fn_vInitFile(unsigned char _ucFlags,
                                         void *_p_stFile);

unsigned char __cdecl SNA_fn_bFileUseProtection(SNA_PC_tdstStream *_p_stFile);

unsigned char __cdecl SNA_fn_bFileUseEncryption(SNA_PC_tdstStream *_p_stFile);

unsigned char __cdecl SNA_fn_bFileUseChecksum(SNA_PC_tdstStream *_p_stFile);

size_t __cdecl SNA_fn_ulFRead(void   *_p_vBuffer,
                              size_t  _ulSize,
                              size_t  _ulCount,
                              SNA_PC_tdstStream *_p_stFile);

#endif
