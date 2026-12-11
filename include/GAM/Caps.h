#ifndef RAYMAN2_GAM_CAPS_H
#define RAYMAN2_GAM_CAPS_H

struct tdstEngineObject_;

void          __cdecl fn_vSetCapabilities(void *p_stObject, unsigned long ubf32Capabilities);
unsigned long __cdecl fn_ulGetCapabilities(void *p_stObject);
void          __cdecl fn_vAddCapabilities(void *p_stObject, unsigned long ubf32Capabilities);
void          __cdecl fn_vSubCapabilities(struct tdstEngineObject_ *p_stObject, unsigned long ubf32Capabilities);
void          __cdecl fn_vChangeCapabilities(void *p_stObject, unsigned long ubf32Capabilities, long lValue);

#endif
