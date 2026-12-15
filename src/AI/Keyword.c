#include <stdio.h>
#include "AI/AI_types.h"
#include "AI/ProtKey.h"
#include "ERM/CpaError.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "AI/AI_globals.h"
#include "GAM/GAM_types.h"
#include "AI/ActConst.h"
#include "AI/StrIntel.h"
#include "AI/EnumKey.h"
#include "AI/WP_Handl.h"
#include "FON/FonPub.h"

/* 0x00501BD0 */
tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit)
{
	if(M_NodeToSkip(p_stTreeInit))
	{
		return (p_stTreeInit+M_NodeToSkip(p_stTreeInit));
	}
	else
	{
		p_stTree = fn_p_stSwapNextParameter(p_stTree + 1);
		M_NodeToSkip(p_stTreeInit)=(unsigned short) (p_stTree-p_stTreeInit);
	}
	return p_stTree;
}
