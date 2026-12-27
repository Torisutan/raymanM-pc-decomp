#ifndef GAM_SPECIF_PC_BASIC_H
#define GAM_SPECIF_PC_BASIC_H

extern long GAM_PC_g_lSoundOnHD;

extern long GAM_PC_g_lComplete;

typedef struct stLoadingLevelProperty_
{
    unsigned short uwMaskValue;
    char szScriptTag[2];
} stLoadingLevelProperty;
extern stLoadingLevelProperty GAM_g_a_stLoadingLevel_Properties[2];

#endif
