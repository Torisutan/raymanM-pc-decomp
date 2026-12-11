#include "GLI/texture_lifecycle.h"
#include "GLI/Init_Gli.h"
#include "GLI/cluster3_texture_table.h"
#include "GLI/GLI_types.h"
#include "GLI/Memory.h"
#include "FIL/File.h"
#include "GLI/GLI_globals.h"
#include "GLI/devinfo.h"
#include "GLI/texture_mipmap.h"

/* 0x0040EA30 */
long __cdecl GLI_PC_fn_lGetLodLevelFromSize(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}
