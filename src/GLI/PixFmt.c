#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLD.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/PixFmt.h"
#include <string.h>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define GLI_PC_C_lMaxDefinedPixelFormat 32
static GLD_tdstPixelFormat GLD_g_aDEFstDefinedPixelFormats[GLI_PC_C_lMaxDefinedPixelFormat] = {

    { 0x0, 0, 0x00, 0x00000000, 0, 0, 0x0, 0x0, 0, 0x0, 0x0, 0, 0x0, 0x0, 0, 0x0, 0x00000000 },
    { 0x1, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 0x5, 0x3e0, 5, 0xa, 0x7c00, 0, 0x0, 0x00000000 },
    { 0x2, 1, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 0x5, 0x3e0, 5, 0xa, 0x7c00, 1, 0xf, 0x00008000 },
    { 0x3, 0, 0x10, 0x0000ffff, 2, 5, 0xa, 0x7c00, 5, 0x5, 0x3e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0x4, 1, 0x10, 0x0000ffff, 2, 5, 0xa, 0x7c00, 5, 0x5, 0x3e0, 5, 0x0, 0x1f, 1, 0xf, 0x00008000 },
    { 0x5, 1, 0x10, 0x0000ffff, 2, 4, 0x0, 0xf, 4, 0x4, 0xf0, 4, 0x8, 0xf00, 4, 0xc, 0x0000f000 },
    { 0x6, 0, 0x18, 0x00ffffff, 3, 8, 0x0, 0xff, 8, 0x8, 0xff00, 8, 0x10, 0xff0000, 0, 0x0, 0x00000000 },
    { 0x7, 1, 0x20, 0xffffffff, 4, 8, 0x0, 0xff, 8, 0x8, 0xff00, 8, 0x10, 0xff0000, 8, 0x18, 0xff000000 },
    { 0x8, 1, 0x20, 0xffffffff, 4, 8, 0x0, 0xff, 8, 0x8, 0xff00, 8, 0x10, 0xff0000, 8, 0x0, 0x00000000 },
    { 0x9, 0, 0x18, 0x00ffffff, 3, 8, 0x10, 0xff0000, 8, 0x8, 0xff00, 8, 0x0, 0xff, 0, 0x0, 0x00000000 },
    { 0xa, 1, 0x20, 0xffffffff, 4, 8, 0x10, 0xff0000, 8, 0x8, 0xff00, 8, 0x0, 0xff, 8, 0x18, 0xff000000 },
    { 0xb, 1, 0x20, 0xffffffff, 4, 8, 0x10, 0xff0000, 8, 0x8, 0xff00, 8, 0x0, 0xff, 8, 0x0, 0x00000000 },
    { 0xc, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 6, 0x5, 0x7e0, 5, 0xb, 0xf800, 0, 0x0, 0x00000000 },
    { 0xd, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 0x5, 0x3e0, 6, 0xa, 0xfc00, 0, 0x0, 0x00000000 },
    { 0xe, 0, 0x10, 0x0000ffff, 2, 6, 0x0, 0x2f, 5, 0x6, 0x7c0, 5, 0xb, 0xf800, 0, 0x0, 0x00000000 },
    { 0xf, 1, 0x10, 0x0000ffff, 2, 5, 0x1, 0x3e, 5, 0x6, 0x7c0, 5, 0xb, 0xf800, 1, 0x0, 0x00000001 },
    { 0x10, 0, 0x10, 0x0000ffff, 2, 5, 0xb, 0xf800, 6, 0x5, 0x7e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0x11, 0, 0x10, 0x0000ffff, 2, 6, 0xa, 0xfc00, 5, 0x5, 0x3e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0x12, 0, 0x10, 0x0000ffff, 2, 5, 0xb, 0xf800, 5, 0x6, 0x7c0, 6, 0x0, 0x2f, 0, 0x0, 0x00000000 },
};
static short GLD_g_xNumberOfDefinedPixelFormats = 19;

#include "POS.h"
#include "GLI.h"

#include "GLI/Specif/PC_DevInfo.h"

/* 0x00424940 */
void GLD_vSetDefinedPixelFormat ( GLD_tdpstPixelFormat p_stPixelFormat, ACP_tdxIndex xPixelFormatNumber )
{
    *p_stPixelFormat = GLD_g_aDEFstDefinedPixelFormats[xPixelFormatNumber];
}

/* 0x00424960 */
ACP_tdxBool __cdecl GLD_bGetPixelFormatOfDevice(GLD_tdpstPixelFormat p_stDstPixelFormat,
                                                short hDev, short hVP)
{
    (void)hVP;
    if (GLD_pGetDevice(hDev) == NULL) {
        return 0;
    }
    GLD_vSetDefinedPixelFormat(p_stDstPixelFormat, (ACP_tdxIndex)GLI_g_stCaps.ucPrimarySurfacePixelFormat);
    return 1;
}

/* 0x00424990 */
void __cdecl GLD_vBitmapConvert16bPixelFormat(GLD_tdpstPixelFormat p_stDstPixelFormat,
                                              GLD_tdpstPixelFormat p_stSrcPixelFormat,
                                              unsigned short *p_usBuffer, long lBufferSize)
{
    unsigned short *p_usPixel;
    unsigned short *p_usEnd;
    unsigned short usRed, usGreen, usBlue;
    long lSrcRed, lSrcGreen, lSrcBlue;
    long lDstRed, lDstGreen, lDstBlue;

    if (p_stDstPixelFormat->xFormatNumber != p_stSrcPixelFormat->xFormatNumber)
    {
        lSrcRed   = 8 - p_stSrcPixelFormat->lRedNbBits;
        lSrcGreen = 8 - p_stSrcPixelFormat->lGreenNbBits;
        lSrcBlue  = 8 - p_stSrcPixelFormat->lBlueNbBits;
        lDstRed   = 8 - p_stDstPixelFormat->lRedNbBits;
        lDstGreen = 8 - p_stDstPixelFormat->lGreenNbBits;
        lDstBlue  = 8 - p_stDstPixelFormat->lBlueNbBits;
        p_usEnd = p_usBuffer + lBufferSize / 2;
        for (p_usPixel = p_usBuffer; p_usPixel < p_usEnd; p_usPixel++)
        {
            usRed = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulRedMask) >> p_stSrcPixelFormat->lRedShift);
            usRed = (unsigned short)(usRed << lSrcRed);
            usRed >>= lDstRed;
            usGreen = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulGreenMask) >> p_stSrcPixelFormat->lGreenShift);
            usGreen = (unsigned short)(usGreen << lSrcGreen);
            usGreen >>= lDstGreen;
            usBlue = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulBlueMask) >> p_stSrcPixelFormat->lBlueShift);
            usBlue = (unsigned short)(usBlue << lSrcBlue);
            usBlue >>= lDstBlue;
            *p_usPixel = (unsigned short)((usRed << p_stDstPixelFormat->lRedShift) | (usGreen << p_stDstPixelFormat->lGreenShift) | (usBlue << p_stDstPixelFormat->lBlueShift));
        }
    }
}

/* 0x00424AE0 */
void __cdecl GLD_vBitmapConvert24bTo16bPixelFormat(unsigned short *p_usDstBuffer,
                                                   unsigned char *p_ucSrcBuffer,
                                                   long lWidth, long lHeight)
{
    long lX, lY;
    unsigned long ulRed, ulGreen, ulBlue;

    for (lY = 0; lY < lHeight; lY++)
    {
        for (lX = 0; lX < lWidth; lX++)
        {
            ulRed = *p_ucSrcBuffer;
            ulGreen = *++p_ucSrcBuffer;
            ulBlue = *++p_ucSrcBuffer;
            p_ucSrcBuffer++;
            p_usDstBuffer[lY * lWidth + lX] = (unsigned short)((((unsigned short)ulRed >> 3) << 11) | (((unsigned short)ulGreen >> 2) << 5) | (ulBlue >> 3));
        }
    }
}

unsigned char GLD_PC_g_a_ucRgbScanline[0x8000] = { 0 };
unsigned char GLD_PC_g_a_ucFloatRgbScanline[0x8000] = { 0 };
