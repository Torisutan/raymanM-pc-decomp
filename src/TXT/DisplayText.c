#include "CPA_std.h"
#include "MTH/MTH3D.h"
#include "GEO.h"
#include "GLD/GLD_Pub.h"
#include "GLI.h"
#include "GAM.h"
#include "TXT/DisplayText.h"
#include "GLI/u_Draw.h"
#include "GLI/Object.h"
#include "GLI/Material.h"

unsigned char TXT_g_EndCode[2];
float TXT_g_CurrentHeightRatio;
float TXT_g_CurrentWidthRatio;
long TXT_g_GettingExtents;
float g_fInterLetterRatio;
float g_fOOTexWidth;
float g_fOOTexHeight;
struct GLI_tdstMaterial_ *g_hMaterialForText;
long TXT_g_WeirdThing;
float TXT_Time;
unsigned char g_ucPreviousChar;
GEO_tdstColor g_stCurrentColor;
GEO_tdstColor g_stColor;
float g_fLetterHeightMax;
unsigned char g_szTmpStringToDisplay[300];
GLD_tdstViewportAttributes *g_p_stVpt;
void *g_p_TextData;
float g_fCurrentSizeFontH;
float g_fCurrentSizeFontW;
unsigned char g_ucCurrentNumFont;
unsigned char g_ucCurrentNumTextureFont;
unsigned long TXT_g_ulDefaultColor;
_JFFTXT_ g_JFFTXT[200];
float TXT_g_StringExtents[4];
_tdstFont g_ListOfFonts[2];
_tdstBitmapFont g_TabBitmapFont[50];
unsigned char g_NbFont;
unsigned char g_ucNbFontBitmap;

extern void TXT_ChangeDefaultColor(float xR, float xG, float xB);
extern void TXT_vInit(void);

/* 0x0053F3F0 */
void fn_vInitFont(void)
{
    g_NbFont = 0;
    g_ucNbFontBitmap = 0;
    TXT_ChangeDefaultColor(1.0f, 1.0f, 1.0f);
    TXT_vInit();
}

void FUN_0053F420(int _iStringNumber)
{
    _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseGame = 1;
}

/* 0x0053F440 */
void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber)
{
    _JFFTXT_* p;
    if (_iStringNumber < 0 || _iStringNumber >= 200)
        return;
    p = &g_JFFTXT[_iStringNumber]; p->ucDrawThisStringDuringPauseInventory = 1;
}

extern unsigned char g_ucCurrentViewport;
extern char g_bCanResize2DSpriteWithPercentAccordingToViewportRatio;
extern void TXT_vDrawString(GLD_tdstViewportAttributes* p_stVpt, _JFFTXT_* p);
extern void GLI_vEnd2DSpritesWithUVs(void);
extern void TEX_fn_vSetTextureCaps(int p_stTexture, int _lTextureCaps);
extern int TEX_fn_lGetTextureCaps(int p_stTexture);
extern void GLI_xSetMaterialTextureForTXT(int hMaterial, int p_stTexture);
extern int TEX_fn_lGetTextureRealWidth(int p_stTexture);
extern int TEX_fn_lGetTextureRealHeight(int p_stTexture);
extern float TXT_fn_fGetKerning(unsigned char ucFont, unsigned char ucFirst, unsigned char ucSecond, _tdstDefCharacter* p_stDefC);
extern void GLI_vDraw2DSpriteWithUVWithOptimization(GLD_tdstViewportAttributes* p_stVpt, float xXMin, float xXMax, float xYMin, float xYMax, float xUMin, float xUMax, float xVMin, float xVMax, int hMaterial);
extern int TXT_bFirstAlert;
extern float atoff(const char* _szString);
extern float sinf(float _xValue);
extern void ComputePixelWidthAndHeightOfString(unsigned char* szText, float* W, float* H);
extern float TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW);
extern float TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH);
extern void TXT_vDrawAStringOnLine(float fX, float fY, unsigned char* szText, _JFFTXT_* p);
extern void TXT_vReinitStates(void);
extern unsigned char GLI_g_bUnknown6152EC;
extern void FUN_0040E890(void);
extern void FUN_0040E8B0(void);

static __inline unsigned int TXT_strlen(const char *s)
{
    unsigned int n = 0;
    while (s[n]) n++;
    return n;
}
static __inline char *TXT_strchr(char *s, char c)
{
    while (*s && *s != c) s++;
    return *s ? s : NULL;
}
static __inline void TXT_memcpy(char *d, char *s, unsigned int n)
{
    while (n--) *d++ = *s++;
}
static __inline int TXT_atoi(char *s)
{
    int n = 0;
    while (*s) n = n * 10 + (*s++ - '0');
    return n;
}

void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        p->pString = pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, MTH3D_tdstVector* p_stPosition, float xSize, char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        p->pString = pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->xTempSize = xSize;
        p->bOther = 0x60;
        if (ViewportNumber == 0)
        {
            p->DestinationViewport = 0xff;
        }
        else
        {
            p->DestinationViewport = ViewportNumber - 1;
        }
    }
}

void JFFTXT_vAddText(int StringNumber, MTH3D_tdstVector* p_stPosition, unsigned char* pszString, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        p->pString = (int)pszString;
        p->ulColor = TXT_g_ulDefaultColor;
        p->ucTransparency = (unsigned char)xParameter;
        p->ucDrawThisStringDuringSaveGame = 1;
        p->bFrozenDisplay = 0;
        p->a3_Pos[0] = p_stPosition->xX;
        p->a3_Pos[1] = p_stPosition->xY;
        p->a3_Pos[2] = p_stPosition->xZ;
        p->bOther = 0;
        p->DestinationViewport = 255;
    }
}

/* 0x0053F5A0 */
void TXT_vSetColor(int StringNumber, unsigned int ulRed, unsigned int ulGreen, unsigned int ulBlue)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->ulColor = (ulRed << 16) | (ulGreen << 8) | ulBlue;
    }
}

/* 0x0053F5D0 */
void TXT_vSetTransparence(int StringNumber, unsigned int ulTransparence)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->ucTransparency = ulTransparence;
    }
}

/* 0x0053F5F0 */
void TXT_vDoFadeIn(int StringNumber)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->bOther = 1;
        p_stJFFTXT->ucTransparency = 1;
    }
}

/* 0x0053F610 */
void TXT_vDoFadeOut(int StringNumber)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        p_stJFFTXT->bOther = 2;
    }
}

/* 0x0053F630 */
void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff)
{
    _JFFTXT_* p_stJFFTXT;
    if (StringNumber < 200) {
        p_stJFFTXT = &g_JFFTXT[StringNumber];
        if (bOnOff)
            p_stJFFTXT->bOther |= 8;
        else
            p_stJFFTXT->bOther &= ~8;
    }
}

/* 0x0053F670 */
void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter)
{
    _JFFTXT_* p;
    if (StringNumber < 200) {
        p = &g_JFFTXT[StringNumber];
        switch (ID) {
        case 0:
            p->ucTransparency = (int)xParameter;
            break;
        case 2:
            p->bOther = 1;
            if (!p->ucTransparency) {
                p->ucTransparency = 1;
            }
            break;
        case 3:
            p->bOther = 2;
            break;
        case 4:
            p->a3_Pos[2] = xParameter;
            break;
        case 5:
            if ((int)xParameter == 0) {
                p->bOther &= ~4;
                break;
            }
            else {
                p->bOther |= 4;
                p->EffectParameter = (int)xParameter;
            }
            break;
        case 6:
            if (xParameter == 1.0f) {
                p->bOther |= 8;
            }
            else {
                p->bOther &= ~8;
            }
            break;
        case 7:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x10;
                p->ucForcedColor = 0;
                break;
            case 1:
                p->bOther |= 0x10;
                p->ucForcedColor = 1;
                break;
            case 2:
                p->bOther |= 0x10;
                p->ucForcedColor = 2;
                break;
            case 3:
                p->bOther |= 0x10;
                p->ucForcedColor = 3;
                break;
            }
            break;
        case 8:
            switch ((int)xParameter) {
            case 0:
                p->bOther &= ~0x80;
                break;
            case 1:
                p->bOther |= 0x80;
            }
            break;
        }
    }
}

/* 0x0053F7C0 */
void JFFTXT_vModifyCaracter(int StringNumber, int Position, int newcar)
{
    _JFFTXT_* p;
    unsigned char* s;

    if (StringNumber < 200)
    {
        p = &g_JFFTXT[StringNumber];
        if (p->pString != 0)
        {
            s = (unsigned char*)p->pString;
            s += Position;
            *s = newcar;
        }
    }
}

void TXT_vInit(void)
{
    int i;
    static unsigned char ucInitOnlyOnce = 1;

    for (i = 0; i < 200; i++)
    {
        g_JFFTXT[i].pString = 0;
        g_JFFTXT[i].ucTransparency = 0;
        g_JFFTXT[i].bFrozenDisplay = 0;
        g_JFFTXT[i].bOther = 0;
        g_JFFTXT[i].EffectParameter = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
        g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        if (ucInitOnlyOnce)
        {
            g_JFFTXT[i].ucDrawThisStringDuringPauseGame = 0;
            g_JFFTXT[i].ucDrawThisStringDuringPauseInventory = 0;
        }
    }

    TXT_g_ulDefaultColor = 0xffffffff;
    ucInitOnlyOnce = 0;
}

/* 0x0053FA90 */
void TXT_ChangeDefaultColor(float xR, float xG, float xB)
{
    TXT_g_ulDefaultColor = (int)(xR * 255.0f) << 16;
    TXT_g_ulDefaultColor |= (int)(xG * 255.0f) << 8;
    TXT_g_ulDefaultColor |= (int)(xB * 255.0f);
}

float TXT_fn_fGetKerning(unsigned char ucFont, unsigned char ucFirst, unsigned char ucSecond, _tdstDefCharacter* p_stDefC)
{
    unsigned short i;
    _tdstFont* p_stFont = &g_ListOfFonts[ucFont];

    for (i = 0; i < p_stFont->uwNbKerning; i++)
    {
        if (p_stFont->TabOfKerningPairsNotNull[i].wFirst == ucFirst && p_stFont->TabOfKerningPairsNotNull[i].wSecond == ucSecond)
        {
            if (p_stDefC->uwXBlackBox == 0)
                return 0.0f;
            {
                float fKern = (float)p_stDefC->uwW / (float)p_stDefC->uwXBlackBox;
                fKern *= p_stFont->TabOfKerningPairsNotNull[i].wKernAmount;
                return fKern;
            }
        }
    }
    return 0.0f;
}

float TXT_fn_fGetCharPixelWidth(unsigned char cChar, unsigned char ucFont, float fSizeW)
{
    float fWidth;

    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 16.0f;
    fWidth = (float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwW;
    fWidth = TXT_g_CurrentWidthRatio * (fWidth * (0.0015625f * (float)g_p_stVpt->dwWidth));
    return fSizeW * fWidth;
}

float TXT_fn_fGetCharPixelHeight(unsigned char cChar, unsigned char ucFont, float fSizeH)
{
    float fHeight;

    if (!g_ListOfFonts[ucFont].TabOfCharacter[cChar].ucDef)
        return 66.0f;
    fHeight = (float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].uwH;
    fHeight = TXT_g_CurrentHeightRatio * (fHeight * (0.0020833f * (float)g_p_stVpt->dwHeight));
    fHeight += 0.0020833f * (TXT_g_CurrentHeightRatio * ((float)g_p_stVpt->dwHeight * (float)g_ListOfFonts[ucFont].TabOfCharacter[cChar].wYBaseLine));
    return fSizeH * fHeight;
}

void TXT_vDrawString(GLD_tdstViewportAttributes * p_stVpt, _JFFTXT_ * p)
{
    unsigned short L;
    unsigned char* pDest;
    unsigned char* szDisplayString;
    unsigned char g_ucFormatCenter;
    float fRatioVpt;
    float fX;
    float fY;
    unsigned char* szString;

    g_p_stVpt = p_stVpt;
    g_ucCurrentNumFont = 0;
    g_fCurrentSizeFontW = 1.0f;

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
    fRatioVpt = (float)p_stVpt->dwHeight / (float)p_stVpt->dwWidth;
    if (fRatioVpt > 0.75f)
    {
        TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
    }
    else if (fRatioVpt < 0.75f)
    {
        TXT_g_CurrentWidthRatio = fRatioVpt / 0.75f;
    }

    g_stColor.xR = MTH_M_xMul((float)((p->ulColor >> 16) & 0xFF), 0.003921569f);
    g_stColor.xG = MTH_M_xMul((float)((p->ulColor >> 8) & 0xFF), 0.003921569f);
    g_stColor.xB = MTH_M_xMul((float)(p->ulColor & 0xFF), 0.003921569f);
    g_stColor.xA = 1.0f;

    GLI_xSetMaterialAmbientCoef(g_hMaterialForText, &g_stColor);
    GLI_vSetGlobalAlpha((float)p->ucTransparency);

    szString = (unsigned char*)p->pString;
    if (szString)
    {
        fY = p->a3_Pos[1] * (float)p_stVpt->dwHeight * 0.001f;

        if (TXT_g_GettingExtents)
        {
            if (fY < TXT_g_StringExtents[1]) TXT_g_StringExtents[1] = fY;
            if (fY > TXT_g_StringExtents[3]) TXT_g_StringExtents[3] = fY;
        }

        g_ucCurrentNumTextureFont = 50;

        g_ucFormatCenter = 1;

        do
        {
            float H, Lp;
            g_fLetterHeightMax = 0.0f;
            pDest = (unsigned char*)strstr((char*)szString, "\\l");
            if (pDest)
            {
                L = pDest - szString;
                pDest += 2;
            }
            else
            {
                L = TXT_strlen((char*)szString);
            }
            TXT_memcpy((char*)g_szTmpStringToDisplay, (char*)szString, L);
            szDisplayString = g_szTmpStringToDisplay;
            g_szTmpStringToDisplay[L] = 0;
            szString = pDest;

            fX = p->a3_Pos[0] * (float)p_stVpt->dwWidth * 0.001f;

            if (g_szTmpStringToDisplay[0] == '\\')
            {
                switch (g_szTmpStringToDisplay[1])
                {
                case 'j':
                    switch (g_szTmpStringToDisplay[2])
                    {
                    case 'c':
                        g_ucFormatCenter = 3;
                        break;
                    case 'l':
                        g_ucFormatCenter = 1;
                        break;
                    case 'r':
                        g_ucFormatCenter = 2;
                        break;
                    }
                    szDisplayString += 3;
                    break;
                }
            }

            switch (g_ucFormatCenter)
            {
            case 3:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= Lp * 0.5f;
                break;
            case 1:
                break;
            case 2:
                ComputePixelWidthAndHeightOfString(szDisplayString, &Lp, &H);
                fX -= Lp;
                break;
            }
            TXT_vDrawAStringOnLine(fX, fY, szDisplayString, p);

            fY += (4.0f + g_fLetterHeightMax);
        } while (pDest);
    }

    TXT_g_CurrentWidthRatio = 1.0f;
    TXT_g_CurrentHeightRatio = 1.0f;
}

void TXT_GetBoundingBox(int Index, int* x1, int* y1, int* x2, int* y2)
{
    GLD_tdstViewportAttributes* p_stVpt;
    _JFFTXT_* p;
    float fRatioVpt;
    float W;
    float H;

    *y2 = 0;
    *x2 = 0;
    *y1 = 0;
    *x1 = 0;
    p = &g_JFFTXT[Index];
    if (p->pString)
    {
        if (p->DestinationViewport != 255)
            p_stVpt = &g_stEngineStructure.a_stViewportAttr[p->DestinationViewport];
        else
            p_stVpt = &g_stEngineStructure.a_stFixViewportAttr[0];
        TXT_g_CurrentWidthRatio = 1.0f;
        TXT_g_CurrentHeightRatio = 1.0f;
        g_p_stVpt = p_stVpt;
        fRatioVpt = (float)p_stVpt->dwHeight / (float)p_stVpt->dwWidth;
        if (fRatioVpt > 0.75f)
            TXT_g_CurrentHeightRatio = 0.75f / fRatioVpt;
        else if (fRatioVpt < 0.75f)
            TXT_g_CurrentWidthRatio = fRatioVpt / 0.75f;

        ComputePixelWidthAndHeightOfString((unsigned char *)p->pString, &W, &H);
        *x1 = (int)(p->a3_Pos[0] * 0.1f);
        if (p->pString[0] == '\\')
        {
            switch (p->pString[1])
            {
            case 'j':
                switch (p->pString[2])
                {
                case 'c':
                    *x1 = (int)(p->a3_Pos[0] * 0.1f - W * 50.0f / p_stVpt->dwWidth);
                    break;
                case 'l':
                    *x1 = (int)(p->a3_Pos[0] * 0.1f);
                    break;
                case 'r':
                    *x1 = (int)(p->a3_Pos[0] * 0.1f - W * 100.0f / p_stVpt->dwWidth);
                    break;
                }
                break;
            }
        }
        *y2 = (int)(p->a3_Pos[1] * 0.1f);
        *y1 = (int)(*y2 - H * 100.0f / p_stVpt->dwHeight);
        *x2 = (int)(W * 100.0f / p_stVpt->dwWidth + *x1);
    }
}

void TXT_vReinitStates(void)
{
    g_ucCurrentNumTextureFont = 50;
    g_fCurrentSizeFontW = 1.0f;
    g_ucCurrentNumFont = 0;
}

void FUN_005410C0(void)
{
    fn_vInitFont();
}
