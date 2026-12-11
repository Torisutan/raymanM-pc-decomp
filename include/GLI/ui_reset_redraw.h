#pragma once

struct GLI_PC_stProgressUi;

void __cdecl VIG_fn_vLoadBMPVignette(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt);
void __cdecl GLI_PC_fn_vDisableProgressUiAndClearName(struct GLI_PC_stProgressUi *p_stUiObject);
void __cdecl GLI_PC_fn_vSetProgressUiNameAndFormat(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, long lMode);
void __cdecl GLI_PC_fn_vResetAndLoadProgressUiImage(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt);
