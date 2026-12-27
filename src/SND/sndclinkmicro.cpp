#include "SND/sndclink.hpp"

/* 0x0047B1D0 */
unsigned char CLinkMicro::mfn_bApplyPositionAndVelocity(void)
{
    unsigned char b_Answer = 0;
    struct _stVector st_Position;
    struct _stVector st_Velocity;
    struct _stVector st_Normal;
    struct _stVector st_Tangent;

    if (mrstIMicro->pfnPosition(ms32MicroId, &st_Position))
    {
        V3Ds o_Position(st_Position.f32x, st_Position.f32y, st_Position.f32z);

        mroMicro->fv_vSetPos(o_Position.fX, o_Position.fY, o_Position.fZ);
        b_Answer = 1;
    }
    if (mrstIMicro->pfnVelocity(ms32MicroId, &st_Velocity))
    {
        V3Ds o_Speed(st_Velocity.f32x, st_Velocity.f32y, st_Velocity.f32z);

        mroMicro->fv_vSetSpeed(o_Speed.fX, o_Speed.fY, o_Speed.fZ);
    }
    if (mrstIMicro->pfnNormal(ms32MicroId, &st_Normal) && mrstIMicro->pfnTangent(ms32MicroId, &st_Tangent))
    {
        V3Ds o_Front(st_Normal.f32x, st_Normal.f32y, st_Normal.f32z);
        V3Ds o_Tangent(st_Tangent.f32x, st_Tangent.f32y, st_Tangent.f32z);
        V3Ds o_Top(o_Tangent.fY * o_Front.fZ - o_Tangent.fZ * o_Front.fY,
                   o_Tangent.fX * o_Front.fZ - o_Tangent.fZ * o_Front.fX,
                   o_Tangent.fX * o_Front.fY - o_Tangent.fY * o_Front.fX);

        mroMicro->fv_vSetOrientation(o_Front.fX, o_Front.fY, o_Front.fZ, o_Top.fX, o_Top.fY, o_Top.fZ);
    }
    return b_Answer;
}
