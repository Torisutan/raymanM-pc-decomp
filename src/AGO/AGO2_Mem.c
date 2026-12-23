#include "CPA_std.h"
#include "AGO/AGO2_Mem.h"
#include "AGO/AGO2.h"

extern unsigned int g_AGO2_MEM_NbOfAllocatedBlocs;
extern AGO2_MEM_HandleDescriptors g_AGO2_MEM_HandleDescriptors[5000];
extern unsigned int g_AGO2_MEM_NumberOfFreeZones;
extern AGO2_MEM_FreeZone g_AGO2_MEM_FreeZones[1000];
extern void AGO2_MEM_Shrink(void);

extern char g_AGO2_Main_Memory[1048576];

char* AGO2_MEM_GetPointerFromHandle(unsigned int Handle)
{
    unsigned int i;

    i = 0;
    while ((i < g_AGO2_MEM_NbOfAllocatedBlocs) && (g_AGO2_MEM_HandleDescriptors[i].Handle != Handle))
        i++;
    if (i == g_AGO2_MEM_NbOfAllocatedBlocs)
        return 0;
    return (char*)(g_AGO2_MEM_HandleDescriptors[i].Pointer + 16);
}

void AGO2_MEM_FreeFromHandle(unsigned int Handle)
{
    unsigned int HandleDescIndex;
    unsigned int j;
    AGO2_MEM_HandleDescriptors* pCurrentDescriptor;
    void* pBlock;
    void* pEnd;
    unsigned int FreeZoneBefore;
    unsigned int FreeZoneAfter;
    unsigned int k;

    FreeZoneBefore = 1000;
    FreeZoneAfter = 1000;

    HandleDescIndex = 0;
    while ((HandleDescIndex < g_AGO2_MEM_NbOfAllocatedBlocs) && (g_AGO2_MEM_HandleDescriptors[HandleDescIndex].Handle != Handle)) HandleDescIndex++;

    if (HandleDescIndex == g_AGO2_MEM_NbOfAllocatedBlocs) {
        printf("HEHO !!! CA VA PAS LA TETE !!??\n\n");
        return;
    }

    pCurrentDescriptor = &g_AGO2_MEM_HandleDescriptors[HandleDescIndex];
    pBlock = (void*)pCurrentDescriptor->Pointer;
    pEnd = (void*)((char*)pBlock + pCurrentDescriptor->Size);

    for (k = 0; k < g_AGO2_MEM_NumberOfFreeZones; k++) {
        if ((void*)g_AGO2_MEM_FreeZones[k].pStart == pEnd) {
            FreeZoneAfter = k;
        }
        else if ((void*)g_AGO2_MEM_FreeZones[k].pEnd == pBlock) {
            FreeZoneBefore = k;
        }
    }

    if ((FreeZoneAfter == 1000) && (FreeZoneBefore == 1000)) {
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].pStart = (int)pBlock;
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].pEnd = (int)pEnd;
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].Size = pCurrentDescriptor->Size;
        g_AGO2_MEM_NumberOfFreeZones++;
        if (g_AGO2_MEM_NumberOfFreeZones == 1000) {
            AGO2_MEM_Shrink();
        }
    }
    else {
        if ((FreeZoneAfter != 1000) && (FreeZoneBefore != 1000)) {
            g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd = g_AGO2_MEM_FreeZones[FreeZoneAfter].pEnd;
            g_AGO2_MEM_FreeZones[FreeZoneBefore].Size = g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd - g_AGO2_MEM_FreeZones[FreeZoneBefore].pStart;
            for (j = FreeZoneAfter + 1; j < g_AGO2_MEM_NumberOfFreeZones; j++) {
                g_AGO2_MEM_FreeZones[j-1].pStart = g_AGO2_MEM_FreeZones[j].pStart;
                g_AGO2_MEM_FreeZones[j-1].pEnd = g_AGO2_MEM_FreeZones[j].pEnd;
                g_AGO2_MEM_FreeZones[j-1].Size = g_AGO2_MEM_FreeZones[j].Size;
            }
            g_AGO2_MEM_NumberOfFreeZones--;
        }
        else {
            if (FreeZoneAfter != 1000) {
                g_AGO2_MEM_FreeZones[FreeZoneAfter].pStart = (int)pBlock;
                g_AGO2_MEM_FreeZones[FreeZoneAfter].Size += pCurrentDescriptor->Size;
            }
            else {
                g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd = (int)pEnd;
                g_AGO2_MEM_FreeZones[FreeZoneBefore].Size += pCurrentDescriptor->Size;
            }
        }
    }

    for (j = HandleDescIndex + 1; j < g_AGO2_MEM_NbOfAllocatedBlocs; j++) {
        g_AGO2_MEM_HandleDescriptors[j-1].Handle = g_AGO2_MEM_HandleDescriptors[j].Handle;
        g_AGO2_MEM_HandleDescriptors[j-1].Size = g_AGO2_MEM_HandleDescriptors[j].Size;
        g_AGO2_MEM_HandleDescriptors[j-1].Pointer = g_AGO2_MEM_HandleDescriptors[j].Pointer;
    }
    g_AGO2_MEM_NbOfAllocatedBlocs--;
}
