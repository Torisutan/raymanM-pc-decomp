#define _CRTIMP
#include <stdio.h>

FILE *FUN_00485450(const char *czName, const char *czMode)
{
    return fopen(czName, czMode);
}

int FUN_00485460(FILE *p_File)
{
    return fclose(p_File);
}

int FUN_00485470(FILE *p_File, long lOffset, int iFrom)
{
    fseek(p_File, lOffset, iFrom);
    return ftell(p_File);
}

int FUN_00485490(FILE *p_File)
{
    return ftell(p_File);
}

unsigned int FUN_004854A0(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fread(pv_Data, uiSize, uiCount, p_File);
}

unsigned int FUN_004854B0(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File)
{
    return fwrite(pv_Data, uiSize, uiCount, p_File);
}

int FUN_004854C0(FILE *p_File)
{
    return feof(p_File);
}
