#include "GAM.h"
#include "HIE/HieSpObj.h"
#include "GAM/TextFrmt.h"
#include <string.h>
#include <stdlib.h>
#include "POS.h"
#include "RND/RND.h"
#include "GAM/ObjsTbls.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieDef.h"
#include "MTH/MTH_flt.h"

HIE_tdxHandleToSuperObject   gp_SuperObjPersoGenerated[MAX_TEXTAFFICHE];
BOOL g_bFreeTextAfficheBlocs[MAX_TEXTAFFICHE];
tdstInfoTextAffiche g_stInfoTextAffiche[MAX_TEXTAFFICHE];

static RND_tdxHandleToRandomIndex gs_hRandomHandleForTFMT = (RND_tdxHandleToRandomIndex) -1;

int OffsetObjectTable = 0;

typedef struct tdstDefaultValuesForCharacter_
{
  MTH_tdxReal m_xCharWidth;
  MTH_tdxReal m_xLineHeight;
  MTH_tdxReal m_xCharZoom;
}tdstDefaultValuesForCharacter;
tdstDefaultValuesForCharacter g_stDefaultValuesForCharacter =  {MTH_C_ZERO, MTH_C_2, MTH_C_ZERO};
static const unsigned long TFMT_C_xMmToUnit_bits = 0x3A83126Fu;
static const unsigned long TFMT_C_xEpsilon_bits  = 0x38D1B717u;
#define TFMT_C_xMmToUnit              (*(const float *)&TFMT_C_xMmToUnit_bits)
#define TFMT_C_xZero                  (0.0f)
#define TFMT_C_xOne                   (1.0f)
#define TFMT_C_xHalf                  (0.5f)
#define TFMT_C_xEpsilon               (*(const float *)&TFMT_C_xEpsilon_bits)

MTH_tdxReal TFMT_ga_fLetterSpacing[TFMT_MAX_WIDTHTABLEELMENT] ;

static __inline unsigned char fn_ucToTableElement ( int _n )
{
	if ( _n < ' ' )
		_n = 0 ;
	else if ( _n >= 'a' && _n <= 'z' )
		_n -= ' ' + ' ' ;
	else if ( _n >= 'A' && _n <= 'Z' )
		_n -= ' ' ;
	else if ( _n >= 160 )
		_n -= ' ' + ' ' ;
	else
		_n -= ' ' ;

	return ( unsigned char ) _n ;
}

#include "GAM/Actions/3dData.h"

MTH_tdxReal TFMT_ga_fLetterScale[TFMT_MAX_WIDTHTABLEELMENT] ;
unsigned long TFMT_ga_ulNbScale = 0 ;

/* 0x0043B560 */
void __cdecl TFMT_vSetDefaultValuesCharacter(
    MTH_tdxReal _xCharWidth, MTH_tdxReal _xLineHeight, MTH_tdxReal _xCharZoom)
{
	g_stDefaultValuesForCharacter.m_xCharWidth  = MTH_C_ZERO ;
	if ( MTH_M_bGreaterEqual(_xLineHeight, MTH_C_ZERO) )
	{
		g_stDefaultValuesForCharacter.m_xLineHeight = _xLineHeight;

	}
	if ( MTH_M_bGreaterEqual(_xCharZoom, MTH_C_ZERO) )
	{
		g_stDefaultValuesForCharacter.m_xCharZoom   = _xCharZoom;
	}
    TFMT_vInitScapingTable(_xCharWidth);
}

/* 0x0043B5B0 */
void __cdecl TFMT_vInitFormatterStatus(tdstTfmtStatus *_p_stStatus,
                                       HIE_tdstSuperObject *_hSuperObjPerso,
                                       MTH_tdxReal _xScreenWidth)
{
    OffsetObjectTable = 0;

	if ( gs_hRandomHandleForTFMT == -1 )
		gs_hRandomHandleForTFMT = RND_fn_hReserveANewHandleIndex();

    _p_stStatus->xScreenWidth = _xScreenWidth;
    _p_stStatus->xBaseCharX = _p_stStatus->xBaseCharZ = TFMT_C_xZero;
    _p_stStatus->xBaseToAddX = TFMT_C_xZero;
	_p_stStatus->xCharWidth = g_stDefaultValuesForCharacter.m_xCharWidth;
	_p_stStatus->xLineHeight = g_stDefaultValuesForCharacter.m_xLineHeight;
	_p_stStatus->xCharZoom = g_stDefaultValuesForCharacter.m_xCharZoom;
    _p_stStatus->xCurCharZoom = TFMT_C_xZero;
    _p_stStatus->cJustificationMode = 'l';
    _p_stStatus->hSourceObjectTable = fn_hGetObjectsTableOfFamilyByIndex(
        fn_h3dDataGetFamily(M_GetMSHandle(_hSuperObjPerso,3dData)), 0);
    _p_stStatus->xRandomPosRadius = TFMT_C_xZero;
}

char *TFMT_pszReadNextChar2(
                             tdstTfmtStatus            *_p_stStatus,
                             HIE_tdstSuperObject        *_hSuperObjPerso,
                             char                       *_pszCurrentChar,
                             unsigned char              *_p_ucReturnedChar,
                             ACP_tdxBool                *_p_bLineBreak,
                             BOOL                       bDisplayFullString,
                             short                      *wCurrentChar,
                             unsigned long              *ulEvent,
                             unsigned long              **ulDelay,
                             short                      *wCurrentChar4Channels,
                             unsigned short             *p_uwIndexOfChar
                          )
{
    register unsigned char ucChar;
    register unsigned short uwLenString;
    long lNbChar = 0;
    MTH_tdxReal xPrevZoom, xPrevWidth = 0, xWidth = 0;
    MTH_tdxReal xZoom = 0;
    ACP_tdxBool bStartLine;

    *_p_bLineBreak = FALSE;
    xPrevZoom = MTH_C_ZERO;

    if (!bDisplayFullString)
    {
        register long i = 0;

        bStartLine = TRUE;
        uwLenString = (unsigned short) strlen(_pszCurrentChar);
        ucChar = (unsigned char) *(_pszCurrentChar + *wCurrentChar);

        if (*ulEvent)
        {
            if (ucChar == '/')
            {
                ucChar = (unsigned char) (*(_pszCurrentChar + *wCurrentChar) + 1);
                if ((ucChar == 'E') || (ucChar == 'e'))
                {
                    (*wCurrentChar)++;

                    *ulEvent = (unsigned long) atoi(_pszCurrentChar + (++(*wCurrentChar)));
                    while (*(_pszCurrentChar + (*wCurrentChar)++) != ':');
                }
                else
                {
                    *ulEvent = 0;
                }
            }
            else
            {
                *ulEvent = 0;
            }

            *_p_ucReturnedChar = 0;
            _pszCurrentChar += uwLenString;
            return _pszCurrentChar;
        }

        while (ucChar == '/')
        {
            ucChar = (unsigned char) _pszCurrentChar[++(*wCurrentChar)];
            if ((ucChar == 'E') || (ucChar == 'e'))
            {

                *ulEvent = (unsigned long) atoi(_pszCurrentChar + (++(*wCurrentChar)));
                while (*(_pszCurrentChar + (*wCurrentChar)++) != ':');

                *_p_ucReturnedChar = 0;
                _pszCurrentChar += uwLenString;
                return _pszCurrentChar;
            }
            else if ((ucChar == 'D') || (ucChar == 'd') || (ucChar == 'P') || (ucChar == 'p'))
            {

                **ulDelay = (unsigned long) atoi(_pszCurrentChar + (++(*wCurrentChar)));
                if ((ucChar == 'P') || (ucChar == 'p'))
                {
                    **ulDelay = -((int) **ulDelay);
                }

                while (*(_pszCurrentChar + (*wCurrentChar)++) != ':');

                *_p_ucReturnedChar = 0;
                _pszCurrentChar += uwLenString;
                return _pszCurrentChar;
            }
            else
            {
                while (*(_pszCurrentChar + (*wCurrentChar)++) != ':');
                ucChar = *(_pszCurrentChar + *wCurrentChar);
            }
        }

        *wCurrentChar4Channels = -1;

        for (; i <= *wCurrentChar; i++)
        {
            ucChar = (unsigned char) *(_pszCurrentChar + i);

            if (ucChar == '/')
            {
                i += TFMT_lProcessFormater(_p_stStatus, _pszCurrentChar + i + 1, _p_bLineBreak, &bStartLine);
            }
            else
            {
                xZoom = _p_stStatus->xCharZoom;

                if (MTH_M_bEqualZero(xZoom))
                {
                    if (TFMT_ga_ulNbScale)
                        xZoom = TFMT_ga_fLetterScale[(lNbChar % TFMT_ga_ulNbScale)];
                    else
                        xZoom = MTH_C_ONE;
                }
                _p_stStatus->xCurCharZoom = xZoom;

                if (_p_stStatus->xCharWidth)
                {
                    xWidth = _p_stStatus->xCharWidth;
                }
                else
                {
                    unsigned char ucTemp = fn_ucToTableElement(ucChar);
                    xWidth = GetLetterSpacing(ucTemp);
                }

                (*wCurrentChar4Channels)++;
                if (!bStartLine)
                {
                    _p_stStatus->xBaseToAddX += MTH_M_xMul(xPrevZoom, xPrevWidth);
                }
                else
                {
                    bStartLine = FALSE;
                }
                lNbChar++;
                xPrevZoom = xZoom;
                xPrevWidth = xWidth;
            }
        }
        _p_stStatus->xCurCharWidth = MTH_M_xMul(xZoom, xWidth);
        _p_stStatus->xBaseCharX += _p_stStatus->xBaseToAddX;
    }

    else
    {
        bStartLine = FALSE;
        uwLenString = (unsigned short) strlen(_pszCurrentChar);

        lNbChar = *p_uwIndexOfChar;
        while (*_pszCurrentChar++ == '/')
        {
            _pszCurrentChar += TFMT_lProcessFormater(_p_stStatus, _pszCurrentChar, _p_bLineBreak, &bStartLine);
        }

        ucChar = (unsigned char) *(_pszCurrentChar - 1);

        xZoom = _p_stStatus->xCharZoom;
        if (MTH_M_bEqualZero(xZoom))
        {
            if (TFMT_ga_ulNbScale)
                xZoom = TFMT_ga_fLetterScale[(lNbChar % TFMT_ga_ulNbScale)];
            else
                xZoom = MTH_C_ONE;
        }
        _p_stStatus->xCurCharZoom = xZoom;

        if (!bStartLine)
        {
            _p_stStatus->xBaseCharX += _p_stStatus->xBaseToAddX;
        }
        else
        {
            bStartLine = FALSE;
        }

        if (_p_stStatus->xCharWidth)
        {
            _p_stStatus->xBaseToAddX = MTH_M_xMul(xZoom, _p_stStatus->xCharWidth);
        }
        else
        {
            unsigned char ucTemp = fn_ucToTableElement(ucChar);
            _p_stStatus->xBaseToAddX = MTH_M_xMul(xZoom, GetLetterSpacing(ucTemp));
        }
        _p_stStatus->xCurCharWidth = _p_stStatus->xBaseToAddX;
        lNbChar++;
    }

    *_p_ucReturnedChar = ucChar;
    if (!bDisplayFullString)
    {
        _pszCurrentChar += uwLenString;
    }

    *p_uwIndexOfChar = (unsigned short) lNbChar;
    return _pszCurrentChar;
}

/* 0x0043C420 */
void __cdecl fn_vImplementFirstTimeChannelCreation(MS_tdxHandleTo3dData h_Current3dData, unsigned short uwNbChannels)
{

    CHN_tdxHandleToChannelArray hChannelArray;

    h_Current3dData->ulNumberOfChannels = uwNbChannels;
    fn_vInitCSOList(&hChannelArray, uwNbChannels);
    fn_v3dDataSetChannelSOList(h_Current3dData, hChannelArray);
    fn_v3dDataSetFirstActiveChannel(h_Current3dData, hChannelArray);
}

HIE_tdxHandleToSuperObject __cdecl PLA_fn_hFindNextFreeSupObj(void);

void __cdecl fn_vImplementChannelUpdate(HIE_tdstSuperObject *p_stSO, short wChannelIndex, short wSourceObject, MTH_tdxReal xBaseCharX, MTH_tdxReal xBaseCharZ, MTH_tdxReal xCurCharWidth, MTH_tdxReal xRandomPosRadius, MTH_tdxReal xCurCharZoom);

/* 0x0043C650 */
unsigned long TFMT_wPositionModulesAccordingToText2(
                                                     tdstTfmtStatus            *_p_stStatus,
                                                     HIE_tdstSuperObject        *_hSuperObjPerso,
                                                     char                       *_pszText,
                                                     long                       _lStart,
                                                     long                       _lEnd,
                                                     ACP_tdxBool                *bFirstTimeZ,
                                                     short                      *pwCurrentChar,
                                                     unsigned long              *ulDelay
                                                   )
{
    MS_tdxHandleTo3dData                  h_Current3dData      = NULL;
    short             wCurrentLine          = 0,
                      wCurrentChar          = 0,
                      wCurrentChar4Channels = 0;

    unsigned short    uwLenOfString = 0,
                      uwIndexOfChar;

    unsigned long ulEvent = 0;

    BOOL  bDisplayFullString = FALSE;

    char *pszEndText  = _pszText + (_lEnd >= 0 ? _lEnd : strlen(_pszText));

    if (*bFirstTimeZ == TRUE)
    {
        uwLenOfString = (unsigned short) strlen(_pszText);
    }

    wCurrentChar = *pwCurrentChar;

    if (wCurrentChar == -1)
    {
        bDisplayFullString = TRUE;
        wCurrentChar = 0;
    }

    _pszText += _lStart;
    uwIndexOfChar = (unsigned short)_lStart;

    TFMT_vInitFormatterStatus(_p_stStatus, _hSuperObjPerso, MTH_C_ZERO);

    h_Current3dData = M_GetMSHandle(_hSuperObjPerso,3dData);

    while ((_pszText < pszEndText) && *_pszText)
    {

        while (_pszText < pszEndText)
        {
            ACP_tdxBool   bLineBreak;
            unsigned char ucChar;
            short         wSourceObject,
                          wNbObjectsInSourceTable;

            _pszText = TFMT_pszReadNextChar2(_p_stStatus, _hSuperObjPerso, _pszText, &ucChar, &bLineBreak,
                                             bDisplayFullString, &wCurrentChar, &ulEvent, &ulDelay,
                                             &wCurrentChar4Channels, &uwIndexOfChar);

            wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements(_p_stStatus->hSourceObjectTable);

            if (ucChar < ' ')
            {
                wSourceObject = -1;
            }
            else
            {
                unsigned char ucTemp = fn_ucToTableElement(ucChar);
                wSourceObject = (short)(ucTemp + OffsetObjectTable);
            }

            if (wSourceObject < 0 || wSourceObject >= wNbObjectsInSourceTable)
            {
                *pwCurrentChar = wCurrentChar;
                return ulEvent;
            }
            else
            {

                if (*bFirstTimeZ == TRUE)
                {
                    fn_vImplementFirstTimeChannelCreation(h_Current3dData, uwLenOfString);
                    *bFirstTimeZ = FALSE;
                }

                fn_vImplementChannelUpdate(_hSuperObjPerso, wCurrentChar4Channels, wSourceObject,
                                         _p_stStatus->xBaseCharX, _p_stStatus->xBaseCharZ,
                                         _p_stStatus->xCurCharWidth, _p_stStatus->xRandomPosRadius,
                                         _p_stStatus->xCurCharZoom);
            }
            wCurrentChar4Channels ++;
            *pwCurrentChar = ++wCurrentChar;
        }
        wCurrentLine ++;
    }

    return ulEvent;
}

/* 0x0043C820 */
void TFMT_vChangeLetter
(
	HIE_tdstSuperObject *hSuperObjPerso ,
	unsigned char ucPosLetter ,
	unsigned char ucLetter
)
{
	MS_tdxHandleTo3dData              h_Current3dData          = NULL ;
	CHN_tdxHandleToChannelArray       hChannelArray            = NULL ;
	tdstAChannel                      *p_stChannel             = NULL ;
	struct tdstObjectsTableElement_   * d_stCurrentObjectsTable = NULL ;

	short wSourceObject = 0 , wNbObjectsInSourceTable = 0 ;

	h_Current3dData         = M_GetMSHandle(hSuperObjPerso,3dData);
	d_stCurrentObjectsTable = fn_h3dDataGetCurrentObjectsTable(h_Current3dData)->d_stObjectsTable;
	hChannelArray           = h_Current3dData->hArrayOfChannels;

	wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements( fn_hGetObjectsTableOfFamilyByIndex( fn_h3dDataGetFamily(h_Current3dData), 0 ) );

	if ( ucLetter < ' ' )
	{
		wSourceObject = -1 ;
	}
	else
	{
		unsigned char ucTemp = fn_ucToTableElement ( ucLetter ) ;
		wSourceObject = (short) ( ucTemp + OffsetObjectTable ) ;
	}

	if ( ( wSourceObject < 0 ) || ( wSourceObject >= wNbObjectsInSourceTable ) )
	{
		wSourceObject = 0 ;
	}
	else
	{

		p_stChannel = &hChannelArray[ucPosLetter];

		HIE_M_vSetSuperObjectMember(p_stChannel->hSupObject, ulTypeOfLinkedObject, (d_stCurrentObjectsTable+wSourceObject)->h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject);
		HIE_M_vSetSuperObjectMember(p_stChannel->hSupObject, hLinkedObject.p_Void, (d_stCurrentObjectsTable+wSourceObject)->h_Target);
	}
}

/* 0x0043C8E0 */
void __cdecl TFMT_vInitTextAfficheStructure(void)
{
    register int iCpt = 0;
    register int iSizeOfStructure = sizeof(tdstInfoTextAffiche);

    for (; iCpt < MAX_TEXTAFFICHE; iCpt++)
    {
        memset( &g_stInfoTextAffiche[iCpt], 0x00, iSizeOfStructure );
        g_stInfoTextAffiche[iCpt].bFirstInit = 1;
        g_bFreeTextAfficheBlocs[iCpt] = 1;
        gp_SuperObjPersoGenerated[iCpt] = NULL;
    }
}

/* 0x0043C930 */
unsigned char TFMT_ucNumberOfCurrentTextAffiche( HIE_tdstSuperObject *p_SuperObjPersoTreated )
{
    register unsigned char i;
    for (i = 0; i < MAX_TEXTAFFICHE; i++)
    {
        if (p_SuperObjPersoTreated == gp_SuperObjPersoGenerated[i])
        {
            return i;
        }
    }

    return i ;
}

/* 0x0043C960 */
unsigned char __cdecl TFMT_ucSetNumber4CurrentTextAffiche(void)
{
    register unsigned char i;
    for (i = 0; i < MAX_TEXTAFFICHE; i++)
    {
        if (g_bFreeTextAfficheBlocs[i])
        {
            g_bFreeTextAfficheBlocs[i] = FALSE;
            return i;
        }
    }

    return i;
}

/* 0x0043C9A0 */
void __cdecl TFMT_ucClearNumberOfCurrentTextAffiche(HIE_tdstSuperObject *p_SuperObjPersoTreated)
{
    unsigned char i;

    for (i = 0; i < MAX_TEXTAFFICHE; i++)
    {
        if (p_SuperObjPersoTreated == gp_SuperObjPersoGenerated[i])
        {
            g_bFreeTextAfficheBlocs[i] = 1  ;
            gp_SuperObjPersoGenerated[i] = NULL;
            memset( &g_stInfoTextAffiche[i], 0x00, sizeof(tdstInfoTextAffiche) );
            g_stInfoTextAffiche[i].bFirstInit = 1  ;
            break;
        }
    }
}

/* 0x0043CA10 */
void __cdecl TFMT_vInitScapingTable(MTH_tdxReal _xValue)
{
    long i;

    for (i = 0; i < TFMT_MAX_WIDTHTABLEELMENT; i++)
        TFMT_ga_fLetterSpacing[i] = _xValue;
}

/* 0x0043CA30 */
void TFMT_vUpdateSpacingTable ( char *szText ) {
  char *szCur ;
  int i ;

  szCur = strtok (szText, ":") ;
  TFMT_ga_fLetterSpacing[0] = MTH_M_xDiv(MTH_M_xLongToReal(atol ( szCur )), MTH_M_xLongToReal(1000)) ;

  i=1 ;
  while ( szCur != NULL && i<TFMT_MAX_WIDTHTABLEELMENT ) {
    szCur = strtok (NULL, ":") ;
    if ( szCur != NULL ) {

      TFMT_ga_fLetterSpacing[i] = MTH_M_xDiv(MTH_M_xLongToReal(atol ( szCur )), MTH_M_xLongToReal(1000)) ;
      i++;

      *(szCur-1) = ':' ;
    }
  }
}

/* 0x0043CAB0 */
void TFMT_vUpdateScaleTable ( char *szText ) {
  char *szCur ;
  int i ;

  szCur = strtok (szText, ":") ;
  TFMT_ga_fLetterScale[0] = MTH_M_xDiv(MTH_M_xLongToReal(atol ( szCur )), MTH_M_xLongToReal(1000)) ;
  i=1 ;
  while ( szCur != NULL && i<TFMT_MAX_WIDTHTABLEELMENT ) {
    szCur = strtok (NULL, ":") ;
    if ( szCur != NULL ) {
      TFMT_ga_fLetterScale[i] = MTH_M_xDiv(MTH_M_xLongToReal(atol ( szCur )), MTH_M_xLongToReal(1000)) ;
    i++;
      *(szCur-1) = ':' ;
    }
  }
  TFMT_ga_ulNbScale = i ;
}
