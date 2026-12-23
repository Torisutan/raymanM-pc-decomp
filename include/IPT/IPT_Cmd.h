#ifndef IPT_CMD_H
#define IPT_CMD_H
#include "IPT/IPT_Str.h"

char IPT_fn_cReadCommand(void);
void IPT_fn_vInitCommandLines(void);
void IPT_fn_vClearCommandLines(void);
void IPT_fn_vInitCommandClearLines(struct IPT_tdstEntryElement_ *hClearCommandMode);
void IPT_fn_vInitCommandLinesSwapper(struct IPT_tdstEntryElement_ *hSwapCommandMode);
char *IPT_fn_szGetInternalCommandLine(void);
char *IPT_fn_szGetCommandLine(void);
void IPT_fn_vDecomposeCommandLine(void);
unsigned char IPT_fn_bIsCommandValid(struct IPT_tdstCommandElement_ *hCommand);
char *IPT_fn_szCommandLineAction(void);
char *IPT_fn_szCommandLineAllParameters(void);
char *IPT_fn_szCommandLineAllParametersFrom(unsigned long ulParameter);
char *IPT_fn_szCommandLineParameter(long lParameter);
unsigned char IPT_fn_ucCommandLineNumberOfParameters(void);
void IPT_fn_vCleanString(char *szString);
char IPT_fn_cSearchCommandInCommandList(void);
void IPT_fn_vSearchValidCommandByLetters(void);
void IPT_fn_vAddCommandLineInHistoric(char *szCommand);
char *IPT_fn_szFindPreviousCommandInHistoric(void);
char *IPT_fn_szFindNextCommandInHistoric(void);
unsigned long IPT_fn_ulGetNumberOfCommand(void);
void IPT_fn_vGetCommandeSyntaxe(unsigned long ulCommand, char **p_szCommand, long *p_lParamMin, long *p_lParamMax, char **p_szHelpLine);

#endif
