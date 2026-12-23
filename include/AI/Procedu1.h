#ifndef __PROCEDU1_H__
#define __PROCEDU1_H__

typedef union AI_tduBatchOrderData_
{
	struct
	{
		struct HIE_tdstSuperObject_ *hRefPerso;
		unsigned char ucRefChannel;
	} stPerso;
	struct
	{
		float xX;
		float xY;
		float xZ;
		float xW;
		float xV;
		float xU;
	} stOrientation;
} AI_tduBatchOrderData;

typedef struct AI_tdstBatchOrder_
{
	struct HIE_tdstSuperObject_ *hPersoToMove;
	AI_tduBatchOrderData u;
	unsigned short uwChannel;
	unsigned char ucChannel;
	unsigned char ucPadding;
	unsigned char ucBatchOrderType;
} AI_tdstBatchOrder;

#endif
