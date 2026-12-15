#if !defined(__GET_SET_H__)
#define __GET_SET_H__

#include "AI/EnumFild.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

unsigned char fn_ucSetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam);
unsigned char fn_ucGetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam);

#endif
