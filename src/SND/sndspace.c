#include "CPA_std.h"
#include "SND/SND.h"
#include "SND/sndvect.h"
#include "SND/sndspace.h"
#include "SND/Specif/PC_Sndspace.h"
#include "SND/sndreal.h"
#include "SND/snderr.h"

static SndReal g_rDistBackGround=C_ROLLOFFPARAM_INFINITE;
static SndReal g_rDistSatur=0x80000;
extern void *FUN_004641C0(void);

void SND_CALL SND_fn_vGetDefaultRollOff(RollOffParam *rolloff)
{
    FUN_004641C0();
    rolloff->rDistSatur      = g_rDistSatur;
    rolloff->rDistBackGround = g_rDistBackGround;
}
