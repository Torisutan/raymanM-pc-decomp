#pragma once

long __cdecl GLI_xIsGliInit(void);

void __cdecl GLI_vCloseGli(void);

void __cdecl GLI_vEndofGeometricLoad(void);
void __cdecl GLI_vSignalCurrentMemoryChannel(unsigned char CurrentChannel);
void __cdecl GLI_vKillMemoryChannel(unsigned char CurrentChannel);

extern int GLI_fn_cWindowedModeIsOptimized(void);
extern void GLI_fn_vOptimizedWindowedMode(void);
extern void GLI_fn_vNonOptimizedWindowedMode(void);

void __cdecl GLI_xInitGli(void);

long __cdecl GLI_fn_lGetBrightness(void);

extern float GLI_g_xBrightness;
