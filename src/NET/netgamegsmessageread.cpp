#include "NET/netgamesocket.hpp"

clGSMessage *FUN_00570440(char *p_cData)
{
    clDataBin       oBin;
    clDataSerialize oSerialize;
    clDataList      oList;
    int             iSize;
    unsigned char   ucUnknownA;
    unsigned char   ucType;
    unsigned char   ucUnknownC;
    unsigned char   ucUnknownD;

    iSize = FUN_004B0A70(p_cData);
    ucUnknownA = FUN_0056FDC0(p_cData);
    ucType = FUN_0056FDD0(p_cData);
    ucUnknownC = FUN_0056FDE0(p_cData);
    ucUnknownD = FUN_0056FDF0(p_cData);
    p_cData += 6;
    FUN_0056FF30(p_cData, iSize - 6);
    iSize -= 3;
    oBin.fv_vSet(p_cData, iSize - 3);
    if (!oSerialize.FUN_00558A10(&oBin, &oList))
        return NULL;
    return new clGSMessage(ucType, ucUnknownA, ucUnknownC, ucUnknownD, &oList);
}
