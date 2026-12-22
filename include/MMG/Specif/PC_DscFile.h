#ifndef MMG_SPECIF_PC_DSCFILE_H
#define MMG_SPECIF_PC_DSCFILE_H

extern unsigned char g_ucMemDescSnapshot;

extern unsigned long SNA_g_eFileCurrentlyOpened;

void __cdecl        SNA_fn_vReadSectionFromDscFile(unsigned short nCount);

void                SNA_fn_vOpenDscFileForReading(unsigned long ulArg);

void __cdecl        SNA_fn_vCloseDscFile(void);

unsigned char       SNA_fn_ucGetLoadType(void);

#endif
