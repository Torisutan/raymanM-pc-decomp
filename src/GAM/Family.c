#include "GAM/Family.h"
#include "GAM.h"

#include "GAM/ZeMem.h"
#include "GAM/Micros.h"

/* 0x00438D10 */
tdxHandleToObjectsTablesList __cdecl fn_hGetObjectsTableOfFamilyByIndex(tdxHandleToFamilyList _hFamily, ACP_tdxIndex _xIndex)
{
	ACP_tdxIndex xForMacro = 0;
	tdxHandleToObjectsTablesList hTable;

  LST2_M_StaticGetElementNumber(&(_hFamily->hForObjectsTablesList), hTable, _xIndex, xForMacro);

	return hTable;
}
