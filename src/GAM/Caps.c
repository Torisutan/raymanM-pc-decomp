#include "GAM/Caps.h"
#include "GAM.h"

#define CAPS_M_hStandardGame(o)   (((struct tdstEngineObject_ *)(o))->h_StandardGame)

#define CAPS_M_ulCapabilities(o)  (CAPS_M_hStandardGame(o)->ubf32Capabilities)

unsigned long __cdecl fn_ulGetCapabilities(void *p_stObject)
{
    return CAPS_M_ulCapabilities((struct tdstEngineObject_ *)p_stObject);
}

void __cdecl fn_vAddCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities)
{
    CAPS_M_ulCapabilities(p_stObject) |= ubf32Capabilities;
}

void __cdecl fn_vSetCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities)
{
    CAPS_M_ulCapabilities(p_stObject) = ubf32Capabilities;
}

/* 0x00541450 */
void __cdecl fn_vSubCapabilities(struct tdstEngineObject_ *_p_stObject, unsigned long _ubf32Capabilities)
{
    _p_stObject->h_StandardGame->ubf32Capabilities -= (_p_stObject->h_StandardGame->ubf32Capabilities & _ubf32Capabilities);
}

/* 0x00541470 */
void fn_vChangeCapabilities(struct tdstEngineObject_* _p_stObject, unsigned int _ubf32Capabilities, int lValue)
{
    switch (lValue)
    {
    case 0:
    case 2:
        _p_stObject->h_StandardGame->ubf32Capabilities |= _ubf32Capabilities;
        break;
    case 1:
    case 3:
        _p_stObject->h_StandardGame->ubf32Capabilities = _ubf32Capabilities;
        break;
    case 4:
        _p_stObject->h_StandardGame->ubf32Capabilities -= _p_stObject->h_StandardGame->ubf32Capabilities & _ubf32Capabilities;
        break;
    case 5:
        _p_stObject->h_StandardGame->ubf32Capabilities = 0;
        break;
    }
}
