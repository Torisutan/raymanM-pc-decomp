#include "SND/sndclink.hpp"

/* 0x0046D6F0 */
unsigned char CLinkMicroCont::mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro)
{
    unsigned char b_Answer = 0;

    if (pst_IMicro)
    {
        mstIMicro.X = pst_IMicro->X;
        mstIMicro.Y = pst_IMicro->Y;
        mstIMicro.Z = pst_IMicro->Z;
        mstIMicro.VX = pst_IMicro->VX;
        mstIMicro.VY = pst_IMicro->VY;
        mstIMicro.VZ = pst_IMicro->VZ;
        mstIMicro.DNX = pst_IMicro->DNX;
        mstIMicro.DNY = pst_IMicro->DNY;
        mstIMicro.DNZ = pst_IMicro->DNZ;
        mstIMicro.DTX = pst_IMicro->DTX;
        mstIMicro.DTY = pst_IMicro->DTY;
        mstIMicro.DTZ = pst_IMicro->DTZ;
        mstIMicro.pfnPosition = pst_IMicro->pfnPosition;
        mstIMicro.pfnVelocity = pst_IMicro->pfnVelocity;
        mstIMicro.pfnNormal = pst_IMicro->pfnNormal;
        mstIMicro.pfnTangent = pst_IMicro->pfnTangent;
        b_Answer = 1;
    }
    return b_Answer;
}

/* 0x0046D800 */
CLinkMicroCont &CLinkMicroCont::mfn_roGetInstance(void)
{
    static CLinkMicroCont o_LinkMicroCont;

    return o_LinkMicroCont;
}
