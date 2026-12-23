#ifndef __AGO2_MEM_H__
#define __AGO2_MEM_H__

#include "MTH/MTH3D.h"

typedef struct AGO2_MEM_HandleDescriptors_
{
	unsigned long Handle;
	unsigned long Size;
	long Pointer;
	unsigned long Shrinked;
} AGO2_MEM_HandleDescriptors;

#endif
