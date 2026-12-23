#include "CPA_std.h"
#include "HIE/HieSpObj.h"

extern void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight);

/* 0x0040AA50 */
void HIE_fn_SO_vSetOutLineMode(HIE_tdstSuperObject * _hSO, char bMode, unsigned int ulColor)
{
    if (bMode != 0)
    {
        _hSO->ulFlags |= 0x80000;
    }
    else
    {
        _hSO->ulFlags &= ~0x80000;
    }
    _hSO->ulOutlineColor = ulColor;
}

/* 0x0040AA90 */
void HIE_fn_SO_SetSuperImposedClipping(HIE_tdstSuperObject* _hSO, int _lTop, int _lLeft, int _lBottom, int _lRight)
{
    if ((_hSO->ulFlags & 0x20) == 0x20) {
        _hSO->ulFlags |= 0x40000;
        GAM_fn_vSetFixClippingCoordinates(_lTop, _lLeft, _lBottom, _lRight);
    }
}

/* 0x0040AAD0 */
void HIE_fn_SO_UnsetSuperImposedClipping(HIE_tdstSuperObject* _hSO)
{
    _hSO->ulFlags &= ~0x40000;
}
