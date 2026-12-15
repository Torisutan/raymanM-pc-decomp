#include "FON/fonfont.h"
#include "GAM/GAM_types.h"
#include "FON/fontext.h"
#include "RND/RND.h"
#include <stddef.h>

/* 0x00437E30 */
void FON_fn_vInitFonts(void)
{
    FON_g_stGeneral.uwNumberOfLanguages = 0;
    FON_g_stGeneral.d_sLanguageArray    = 0;
    FON_g_stGeneral.p_stCommonLanguage  = 0;
    FON_g_stGeneral.ulElapsedTime       = 0;
    FON_g_stGeneral.hRandomHandle       = RND_fn_hReserveANewHandleIndex();
}
