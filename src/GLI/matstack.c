#include "GLI/matstack.h"
#include "MTH/MTH3D.h"

POS_tdstCompletePosition g_aDEF_stMatrixStack [ GLI_C_lMaxMatrixInStack ] ;
long                     g_lNbMatrixInStack ;
POS_tdstCompletePosition *g_p_stCurrentMatrix;

void GLI_xInitMatrixStack ( void )
{
    short i;

    g_lNbMatrixInStack = 0;
    for ( i = 0 ; i < GLI_C_lMaxMatrixInStack ; i++ )
        MAT_fn_vSetIdentity(&g_aDEF_stMatrixStack[i]);
    g_p_stCurrentMatrix = &g_aDEF_stMatrixStack[g_lNbMatrixInStack];
    g_lNbMatrixInStack++;
}
