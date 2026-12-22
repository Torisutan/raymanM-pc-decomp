#ifndef GLI_SPECIF_PC_VERTEXCOLOURS_H
#define GLI_SPECIF_PC_VERTEXCOLOURS_H

void GLI_vSerialComputeVertexColorIndexedNoAlpha(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stThis, short sCount, short *psIdx);

void GLI_vSerialComputeVertexColor2NoAlpha(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stThis, short sCount);

void GLI_vSerialComputeVertexColorIndexedAlpha(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stThis, short sCount, short *psIdx);

void GLI_vSerialComputeVertexColor2Alpha(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stThis, short sCount);

#endif
