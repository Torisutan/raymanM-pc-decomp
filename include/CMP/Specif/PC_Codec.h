#ifndef CMP_SPECIF_PC_CODEC_H
#define CMP_SPECIF_PC_CODEC_H

extern unsigned char g_ucCMPModuleId;

void CMP_fn_vFirstInit(void);

void CMP_PC_fn_vEncodeFile(char *src, char *dst, char mode);

unsigned char CMP_PC_fn_bDecodeFile(char *src, char *dst, char mode);

#endif
