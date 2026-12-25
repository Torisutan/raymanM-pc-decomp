#ifndef RAY_SPECIF_PC_LIGHT_H
#define RAY_SPECIF_PC_LIGHT_H

void __cdecl RAY_vComputeAllIPOInSector(HIE_tdstSuperObject *p_stNode, long bShadows);

void __cdecl RAY_vComputeAllSectorRec(HIE_tdstSuperObject *p_stSuperObj, long bShadows);

void __cdecl RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj, long bShadows);

#endif
