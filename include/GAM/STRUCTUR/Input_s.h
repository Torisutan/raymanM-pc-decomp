#if !defined(__INPUT_S_H__)
#define __INPUT_S_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"
#include "IPT/IPT_Hdl.h"

struct tdst_EntryActions_
{
    IPT_tdxHandleToEntryElement hScreenSnapShot;
    IPT_tdxHandleToEntryElement hDisplayModeToggle;
    IPT_tdxHandleToEntryElement hDisplayRaster;
    IPT_tdxHandleToEntryElement hDisplayRasterMode;
    IPT_tdxHandleToEntryElement hDisplayRasterPCU64;
    IPT_tdxHandleToEntryElement hReinitTheMap;
    IPT_tdxHandleToEntryElement hDisplayOnlyStatic;
    IPT_tdxHandleToEntryElement hDisplayLight;
    IPT_tdxHandleToEntryElement hDisplayZDC;
    IPT_tdxHandleToEntryElement hDisplaySectorInfos;
    IPT_tdxHandleToEntryElement hDisplayWaypoints;
    IPT_tdxHandleToEntryElement hDisplayBoundingVolumes;
    IPT_tdxHandleToEntryElement hDisplayRayTraceSegments;
    IPT_tdxHandleToEntryElement hDisplayActivatedGendoors;
    IPT_tdxHandleToEntryElement hClearOptionsDisplayed;
    IPT_tdxHandleToEntryElement hChooseLevel;
    IPT_tdxHandleToEntryElement hChooseLevelUp;
    IPT_tdxHandleToEntryElement hChooseLevelDown;
    IPT_tdxHandleToEntryElement hChooseLevelValidate;
    IPT_tdxHandleToEntryElement hChooseLevelInvalidate;
    IPT_tdxHandleToEntryElement hFlyingMode;
    IPT_tdxHandleToEntryElement hFlyingModeForward;
    IPT_tdxHandleToEntryElement hFlyingModeBackward;
    IPT_tdxHandleToEntryElement hFlyingModeUp;
    IPT_tdxHandleToEntryElement hFlyingModeDown;
    IPT_tdxHandleToEntryElement hFlyingModeLeft;
    IPT_tdxHandleToEntryElement hFlyingModeRight;
    IPT_tdxHandleToEntryElement hFlyingModeLookUp;
    IPT_tdxHandleToEntryElement hFlyingModeLookDown;
    IPT_tdxHandleToEntryElement hFlyingModeStrafeLeft;
    IPT_tdxHandleToEntryElement hFlyingModeStrafeRight;
    IPT_tdxHandleToEntryElement hFlyingModeDoubleSpeed;
    IPT_tdxHandleToEntryElement hFlyingModeHalfSpeed;
    IPT_tdxHandleToEntryElement hMemoryStackLog;
    IPT_tdxHandleToEntryElement hDisplayTextOverScanLimit;
    IPT_tdxHandleToEntryElement hAltDisplayTextOverScanLimit;
    IPT_tdxHandleToEntryElement hEngineMenu_Display;
    IPT_tdxHandleToEntryElement hEngineMenu_Enter;
    IPT_tdxHandleToEntryElement hEngineMenu_Up;
    IPT_tdxHandleToEntryElement hEngineMenu_Down;
    IPT_tdxHandleToEntryElement hEngineMenu_Left;
    IPT_tdxHandleToEntryElement hEngineMenu_Right;
    IPT_tdxHandleToEntryElement hEngineMenu_NextPage;
    IPT_tdxHandleToEntryElement hEngineMenu_PrevPage;
    IPT_tdxHandleToEntryElement hEngineMenu_Shortcut1;
    IPT_tdxHandleToEntryElement hEngineMenu_Shortcut2;
    IPT_tdxHandleToEntryElement hEngineMenu_CloseSubMenu;
    IPT_tdxHandleToEntryElement hEngineMenu_Plus;
    IPT_tdxHandleToEntryElement hEngineMenu_Less;
    IPT_tdxHandleToEntryElement hEngineMenu_Help;
    IPT_tdxHandleToEntryElement hStartStopStep;
    IPT_tdxHandleToEntryElement hPulseStep;
    IPT_tdxHandleToEntryElement hUnknownD0;
    IPT_tdxHandleToEntryElement hDebugCamera;
    IPT_tdxHandleToEntryElement hUnknownD8;
};

EXTERN struct tdst_EntryActions_ g_st_3DOS_EntryActions;

#endif
