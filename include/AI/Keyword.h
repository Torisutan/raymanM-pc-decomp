#ifndef __KEYWORD_H__
#define __KEYWORD_H__

#include "MTH/MTH3D.h"

typedef struct tdst_WhileInfo_
{
	struct tdstNodeInterpret_ * Tree;
	struct tdstNodeInterpret_ * TreeInit;
	struct tdstNodeInterpret_ * TreeCondition;
} tdst_WhileInfo;

#endif
