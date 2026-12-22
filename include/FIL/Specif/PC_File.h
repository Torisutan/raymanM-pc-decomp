#ifndef FIL_SPECIF_PC_FILE_H
#define FIL_SPECIF_PC_FILE_H

#define FIL_PATH_BUFFER_SIZE  0x104

#define FIL_PATH_BUFFER_COUNT 11

extern char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];

#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])

char *__cdecl FIL_PC_fn_szGetDirectoryOfSaveGame(void);
char *__cdecl FIL_PC_fn_szGetDirectoryOfOptions(void);
char *__cdecl FIL_PC_fn_szGetTempPath(void);

void  __cdecl fn_vSetOptionsDataPath(char *szDirectory);

 char *__cdecl fn_szGetVignettesDataPath(void);

void  __cdecl fn_vSetVignettesDataPath(char *szDirectory);

void  __cdecl fn_vSetGraphicsClassesDataPath(char *szDirectory);

void  __cdecl fn_vSetSoundDataPath(char *szDirectory);

    char *__cdecl fn_szGetLevelsDataPath(void);

void  __cdecl fn_vSetLevelsDataPath(char *szDirectory);

void  __cdecl fn_vSetWorldDataPath(char *szDirectory);

void  __cdecl fn_vSetSaveGameDataPath(char *szDirectory);

char *__cdecl fn_szGetGameDataPath(void);

void  __cdecl fn_vSetGameDataPath(char *szDirectory);

char *__cdecl fn_szGetEngineDLLPath(void);

void  __cdecl fn_vSetEngineDLLPath(char *szDirectory);

void fn_vComputeTempDataPath(void);

extern unsigned char g_ucFILModuleId;

#endif
