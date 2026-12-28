#ifndef __PC_DEVICESTATE_H__
#define __PC_DEVICESTATE_H__

#include "GLI/Specif/d3d8.h"

typedef struct GLI_tdstObjectCounters_
{
    long lNbSurfacesCreated;
    long lNbSurfacesReleased;
    long lNbVertexShadersCreated;
    long lNbVertexShadersDeleted;
    long lNbVertexBuffersCreated;
    long lNbBuffersReleased;
    long lUnknown18;
    long lUnknown1C;
    long lNbIndexBuffersCreated;
    long lNbElementsReleased;
    long lUnknown28;
    long lNbTexturesReleased;
} GLI_tdstObjectCounters;

typedef struct GLI_tdstRenderStates_
{
    long  lUnknown0;
    long  lUnknown4;
    float xCullMode;
    long  lUnknownC;
    float xFogStart;
    float xFogEnd;
    unsigned long ulFogColor;
    long  a_lUnknown1C[4];
    long  lZWriteEnable;
} GLI_tdstRenderStates;

typedef struct GLI_tdstTextureStage_
{
    long               a_lUnknown0[8];
    float              xTransform;
    float              xUnknown24;
    IDirect3DTexture8 *p_stTexture;
} GLI_tdstTextureStage;

typedef struct GLI_tdstElementBuffers_
{
    unsigned long           ulUnknown00;
    unsigned long           ulUnknown04;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;
    IDirect3DVertexBuffer8 *a5_p_stUVBuffer[5];
    long                    lNbVertices;
    unsigned long           ulVertexSize;
    unsigned long           ulVertexFormat;
    IDirect3DIndexBuffer8  *p_stIndexBuffer;
    long                    lFirstVertex;
    unsigned long           ulUnknown34;
    short                   a_xIndex[1];
} GLI_tdstElementBuffers;

extern GLI_tdstObjectCounters DAT_0084B6E0;
extern GLI_tdstRenderStates   DAT_008473A0;
extern GLI_tdstTextureStage   DAT_00847440[8];

#endif
