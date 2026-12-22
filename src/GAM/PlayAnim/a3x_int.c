#include "IPT/IPT.h"
#include "MEC.h"
#include "COL/COL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "acp_base.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"

#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#define	A3X_INT_C
#include "GAM/PlayAnim/Interpol/a3x_int.h"

#include <math.h>

signed long		slNext[3]=	{ eQY, eQZ, eQX };
signed short	ax_SinTab[lNbSin];
tdxQuater4		a4_xQuater1=	{ xZero, xZero, xZero, xOne };
SEB_xReal xEps = (SEB_xReal)1e-7;
SEB_xReal xOneSubEps = (SEB_xReal)0.9999999;

/* 0x00448B40 */
void	fn_v_InitSinTab( void )
{	register signed long	slCnt1;

	for	( slCnt1=0 ; slCnt1<lNbSinDiv2 ; slCnt1++ )
		ax_SinTab[slCnt1]=	(short) ((32767.0 * sin((xTwoPi * slCnt1) / lNbSin )) + 0.5);
	for	( slCnt1=lNbSinDiv2 ; slCnt1<lNbSin ; slCnt1++ )
		ax_SinTab[slCnt1]=	(short) ((32767.0 * sin((xTwoPi * slCnt1) / lNbSin )) - 0.5);
}

/* 0x00448BD0 */
void __cdecl fn_v_ExpandQuat(tdxQuater4 _a4_xQuatD, tdxSShortQuater4 _a4_xQuatS)
{	register SEB_xReal	r_xExpandValue	=	xExpandValue;
	_a4_xQuatD[0]=	_a4_xQuatS[0] * r_xExpandValue;
	_a4_xQuatD[1]=	_a4_xQuatS[1] * r_xExpandValue;
	_a4_xQuatD[2]=	_a4_xQuatS[2] * r_xExpandValue;
	_a4_xQuatD[3]=	_a4_xQuatS[3] * r_xExpandValue;
}

/* 0x00448C30 */
void __cdecl fn_v_QuatToMatrix(tdxMatrix33 _a3a3_xMtx, tdxQuater4 _a4_xQuat)
{
    register SEB_xReal  r_xOne;
    register SEB_xReal  xXS, xYS, xZS;

    static SEB_xReal    xWX;
    static SEB_xReal    xWY;
    static SEB_xReal    xWZ;
    static SEB_xReal    xXX;
    static SEB_xReal    xXY;
    static SEB_xReal    xXZ;
    static SEB_xReal    xYY;
    static SEB_xReal    xYZ;
    static SEB_xReal    xZZ;

    xXS= _a4_xQuat[eQX];        xXS+= xXS;
    xYS= _a4_xQuat[eQY];        xYS+= xYS;
    xZS= _a4_xQuat[eQZ];        xZS+= xZS;

    xWX= _a4_xQuat[eQW] * xXS;  xWY= _a4_xQuat[eQW] * xYS;  xWZ= _a4_xQuat[eQW] * xZS;
    xXX= _a4_xQuat[eQX] * xXS;  xXY= _a4_xQuat[eQX] * xYS;  xXZ= _a4_xQuat[eQX] * xZS;
    xYY= _a4_xQuat[eQY] * xYS;  xYZ= _a4_xQuat[eQY] * xZS;  xZZ= _a4_xQuat[eQZ] * xZS;

    r_xOne= MTH_C_ONE;
    _a3a3_xMtx[0][0]=   r_xOne - (xYY + xZZ);
    _a3a3_xMtx[1][0]=   xXY  + xWZ;
    _a3a3_xMtx[2][0]=   xXZ  - xWY;

    _a3a3_xMtx[0][1]=   xXY  - xWZ;
    _a3a3_xMtx[1][1]=   r_xOne - (xXX + xZZ);
    _a3a3_xMtx[2][1]=   xYZ  + xWX;

    _a3a3_xMtx[0][2]=   xXZ  + xWY;
    _a3a3_xMtx[1][2]=   xYZ  - xWX;
    _a3a3_xMtx[2][2]=   r_xOne - (xXX + xYY);
}
