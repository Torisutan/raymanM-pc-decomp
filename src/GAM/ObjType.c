#include "acp_base.h"
#include <stddef.h>
#include "GAM/ObjType.h"
#include "GAM/Options/Options.h"
#include "GAM/Macros.h"
#include "GAM/ErrGame.h"
#include "GAM/STRUCTUR/MemGame.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/STRUCTUR/StdObjSt.h"
#include "GAM/ZeMem.h"

/* 0x00438B40 */
void fn_vFirstInitObjectTypeStructure(void)
{
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hFamilyType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hModelType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hPersonalType);
}

struct tdstEngineObject_ *fn_p_stFindObjectByItsPersonalType(tdObjectType otPersonalType,HIE_tdxHandleToSuperObject p_stSuperObject)
{
 tdstEngineObject *p_stEngineObject = NULL;
 tdstEngineObject *p_stTempEngineObject;
 long lSuperObjectType;
	HIE_tdxHandleToSuperObject p_stChild;
 long i;

 p_stTempEngineObject = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(p_stSuperObject);
 lSuperObjectType = HIE_fn_ulGetSuperObjectType(p_stSuperObject);

 if (  lSuperObjectType==HIE_C_ulActor
     &&M_ObjectGetPersonalType(p_stTempEngineObject)==otPersonalType)
  p_stEngineObject = p_stTempEngineObject;

	HIE_M_ForEachChildOf(p_stSuperObject,p_stChild,i)
 {
  if (p_stEngineObject==NULL)
   p_stEngineObject = fn_p_stFindObjectByItsPersonalType(otPersonalType,p_stChild);
 }

 return(p_stEngineObject);
}

/* 0x00438BC0 */
unsigned char fn_ucFindFamilyIdOfFamilyType(int otType)
{
    tdstObjectTypeElement* hHandleToObjectTypeElement;
    unsigned int i;
    for (i = 0, hHandleToObjectTypeElement = g_stObjectTypes.hFamilyType.hFirstElementDyn; i < (unsigned int)otType; i++, hHandleToObjectTypeElement = hHandleToObjectTypeElement->hNextBrotherDyn) ;
    return hHandleToObjectTypeElement->ucPermanentId;
}

/* 0x00438BE0 */
unsigned char fn_ucFindPersonalIdOfPersonalType(int otType)
{
    tdstObjectTypeElement* hHandleToObjectTypeElement;
    unsigned int i;
    for (i = 0, hHandleToObjectTypeElement = g_stObjectTypes.hPersonalType.hFirstElementDyn; i < (unsigned int)otType; i++, hHandleToObjectTypeElement = hHandleToObjectTypeElement->hNextBrotherDyn) ;
    return hHandleToObjectTypeElement->ucPermanentId;
}

/* 0x00438C00 */
char *fn_szFindPersonalTypeNameOfPersonalType(tdObjectType otType)
{
 tdhHandleToObjectTypeElement hHandleToObjectTypeElement;
 unsigned long i;

 LST2_M_DynamicGetElementNumber(&g_stObjectTypes.hPersonalType,hHandleToObjectTypeElement,(unsigned long)otType,i);

 if (hHandleToObjectTypeElement)
  return(hHandleToObjectTypeElement->szName);
 else
  return(NULL);
}
