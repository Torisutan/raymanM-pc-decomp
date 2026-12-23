#ifndef __VID_PUB_H__
#define __VID_PUB_H__

#include "MTH/MTH3D.h"

typedef struct VID_tdstVideoDescription_
{
	long p_szVideoName;
	long p_szVideoFileName;
} VID_tdstVideoDescription;

typedef struct VID_tdstNextVideoToPlay_
{
	unsigned char ucVideoNumber;
	unsigned char bCanBeInterrupt;
	unsigned char bLoop;
	unsigned char bPlayAfterLevel;
} VID_tdstNextVideoToPlay;

typedef struct VID_tdstGeneral_
{
	unsigned long ulTrueNumberOfVideos;
	unsigned long ulNumberOfVideos;
	unsigned long ulNumberOfLanguages;
	struct VID_tdstVideoDescription_ * p_stVideos;
	struct VID_tdstVideoLanguageDescription_ * a_stVideoLanguages;
	struct VID_tdstNextVideoToPlay_ stNextVideoToPlay;
} VID_tdstGeneral;

#endif
