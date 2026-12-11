#pragma once

#include <stdint.h>

#include "MMG/MMG_alloc.h"

#include "TMP/Tmp_Ext.h"

void __cdecl GLI_PC_fn_vFreeIfNotNull(void **ppUser);

void __cdecl GLI_fn_vTmpFree(void *pUser);
