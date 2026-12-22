#ifndef GLI_SPECIF_PC_LIGHT_H
#define GLI_SPECIF_PC_LIGHT_H

void			GLI_vFogGetColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stOutColor);

extern unsigned char g_ucTableOfActiveLightsForChar[];

typedef struct GLI_tdstZBufferForLight_
{
	long lSizeX;
	long lSizeY;

	MTH_tdxReal xCoefX;
	MTH_tdxReal xCoefY;
	MTH_tdxReal *p_xZBufferMap;
	MTH_tdxReal *p_xMiddleZBufferMap;
}
GLI_tdstZBufferForLight;

#endif
