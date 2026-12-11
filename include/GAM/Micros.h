#ifndef __MICROS_H__
#define __MICROS_H__

#define GAM_C_NBLOCKEVENTSLOTNUMBER		10

#define C_SOUNDOBJECT_MUSIC 1
#define C_SOUNDOBJECT_SECTOR 2

struct _SND_tdstBlockEvent;

void GAM_fn_lSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent *_p_stBlockEvent,unsigned long _ulIndex);

struct _SND_tdstBlockEvent *GAM_p_stGetBlockEventSlotMemory(unsigned long _ulIndex);

#endif
