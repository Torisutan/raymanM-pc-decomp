#ifndef RAYMAN2_GAM_ALWACT_H
#define RAYMAN2_GAM_ALWACT_H

#include "GAM.h"

#if defined(D_AlwAct_StructureDefine)

typedef struct tdstAlwaysActiveCharacter_
{
 LST2_M_DynamicElementDeclaration(tdxHandleToAlwaysActiveCharacterNode)
 struct HIE_tdstSuperObject_ *hAlwActSuperObject;
 unsigned char bDynamicAlwaysActive;
} tdstAlwaysActiveCharacter;

static __inline void fn_vSetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode,struct HIE_tdstSuperObject_ *hCharacter)
{
	tdstAlwaysActiveCharacter *p_stCharNode;

	p_stCharNode = (tdstAlwaysActiveCharacter *)hCharNode;
	p_stCharNode->hAlwActSuperObject = hCharacter;
}

#endif

HIE_tdstSuperObject *fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode);

extern CPA_EXPORT ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter);

tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void);

tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode, unsigned char bTestDynamicAlwaysActive);

#define M_ForEachAlwaysActiveCharacterNode(_hCharNode,_i) \
for														\
(														\
	_i=0,(_hCharNode)=fn_hGetFirstAlwaysActiveCharNode();		\
	_hCharNode;									\
	_i++,(_hCharNode)=fn_hGetNextAlwaysActiveCharNode(_hCharNode, 0)			\
)

#endif
