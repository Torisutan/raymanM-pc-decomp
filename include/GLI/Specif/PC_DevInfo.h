#ifndef GLI_SPECIF_PC_DEVINFO_H
#define GLI_SPECIF_PC_DEVINFO_H

typedef enum tdeDriverCaps
{
	E_DRV_IsHardware = 1 << 0,
	E_DRV_CanUseAGP = 1 << 1,
	E_DRV_CanUseSystemMemory = 1 << 2,
	E_DRV_CanBeWindowed = 1 << 3,
	E_DRV_SupportAlphaTest = 1 << 4,
	E_DRV_ReadjustViewport = 1 << 5

}
tdeDriverCaps;

typedef enum tdeTextureCaps
{
	E_TEX_Support8P = 1 << 0,
	E_TEX_SupportNonSquare = 1 << 1,
	E_TEX_SupportMipMap = 1 << 2,
	E_TEX_SupportMirror = 1 << 3

}
tdeTextureCaps;

typedef struct tdstGliCaps
{
	unsigned long ulSize;
	unsigned long ulDriverCaps;
	unsigned long ulTextureCaps;
	unsigned long ulSurfaceCaps;
	unsigned long ulMemoryCaps;
	unsigned long ulTextureMaxSize;
	unsigned long ulTotalTextureMemory;
	unsigned long ulTotalVideoMemory;
	unsigned long ulTotalAGPMemory;
	unsigned char ucPrimarySurfacePixelFormat;
	float xRefreshRate;
	unsigned long ulUnknown2C;
}
tdstGliCaps;

#define GLI_PC_C_ulDrvCapsReserveTextureMemory  0x80

extern tdstGliCaps GLI_g_stCaps;

#endif
