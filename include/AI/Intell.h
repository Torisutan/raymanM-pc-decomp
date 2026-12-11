#ifndef AI_INTELL_H
#define AI_INTELL_H

struct tdstNodeInterpret_;

struct tdstNodeInterpret_ *fn_p_stSwapNextParameter2(struct tdstNodeInterpret_ *p_stTree);

#include "AI/TypePtr.h"
void fn_vSetProcedureActionReturn(tducActionReturn ucActionReturn);
tducActionReturn fn_ucGetProcedureActionReturn(void);

#endif
