#ifndef GAM_SPECIF_PC_INIT_H
#define GAM_SPECIF_PC_INIT_H

extern void *GAM_PC_g_pvGliLoadResume;

extern void *GAM_PC_g_pvGliLoadExit;

typedef struct GAM_PC_tdstMapLinkPos_
{
    long                                 lSubMapNumber;
    struct MAT_tdstTransformation_    *p_stPosition;
    struct GAM_PC_tdstMapLinkPos_       *p_stNext;
} GAM_PC_tdstMapLinkPos;

extern GAM_PC_tdstMapLinkPos *gs_hFirstSubMapPosition;

#endif
