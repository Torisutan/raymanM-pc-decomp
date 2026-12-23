#ifndef __AGO_H
#define __AGO_H

#include "AGO/AGO_pub.h"

typedef struct AGO_Bitmap_
{
	float a_fCoords[4];
	unsigned long ulWidth;
	unsigned long ulHeight;
	long p_vBitmapSurface;
	unsigned char ucDestinationViewport;
} AGO_Bitmap;

#endif
