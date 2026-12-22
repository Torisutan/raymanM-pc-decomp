#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

struct GLD_tdstViewportAttributes_;

struct MTH3D_tdstVector_;

int GLI_vDrawWorldPlanarSprite(struct MTH3D_tdstVector_ *pPosition,
                               void *pVisualMaterial,
                               float fscaleX,
                               float fscaleY,
                               struct GLD_tdstViewportAttributes_ *_p_stViewport,
                               unsigned long AnimTime);
int GLI_vDrawWorldOrthoPlanarSprite(struct MTH3D_tdstVector_ *pPosition,
                                    void *pVisualMaterial,
                                    float fscaleX,
                                    float fscaleY,
                                    struct GLD_tdstViewportAttributes_ *_p_stViewport,
                                    unsigned long AnimTime,
                                    struct MTH3D_tdstVector_ *p_stV1,
                                    struct MTH3D_tdstVector_ *p_stV2,
                                    int FollowZ);

void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition,
                       struct MTH3D_tdstVector_ *pDirection,
                       float Transparency,
                       struct GLD_tdstViewportAttributes_ *_p_stViewport);

int __cdecl GLI_vDrawWorldSprite(
    MTH3D_tdstVector                  *pPosition,
    void                              *pVisualMaterial,
    MTH_tdxReal                        fscaleX,
    MTH_tdxReal                        fscaleY,
    GLD_tdstViewportAttributes        *_p_stViewport,
    unsigned long                      AnimTime);
