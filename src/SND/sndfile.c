#include "CPA_std.h"
#include "SND/SND.h"
#include "SND/snderr.h"
#include "SND/sndfile.h"
#include "SND/Specif/PC_SndFile.h"
#include "acp_opfi.h"

SndBool SND_CALL SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    return SND_PC_M_ulGetCurrentDirectory(czDir, iMaxChar);
}
