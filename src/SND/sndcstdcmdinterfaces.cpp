#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x00483770 */
usnd::CStdCmdInterfaces::CStdCmdInterfaces(void)
{
    {
        CCmdInterface o_Interface("Playable");

        o_Interface.f_vAddCommand(0, "void Play()", false);
        o_Interface.f_vAddCommand(1, "void Stop()", false);
        o_Interface.f_vAddCommand(2, "void Pause()", false);
        o_Interface.f_vAddCommand(3, "void Resume()", false);
        o_Interface.f_vAddCommand(4, "bool bIsPlaying()", false);
        FUN_00484280(o_Interface);
    }
    {
        CCmdInterface o_Interface("EventTarget");

        o_Interface.f_vAddCommand(5, "void SendEvent(string)", false);
        FUN_00484280(o_Interface);
    }
    {
        CCmdInterface o_Interface("Res2D");

        o_Interface.f_vAddCommand(6, "void SetVolume(float)", false);
        o_Interface.f_vAddCommand(7, "void ChangeVolume(float)", false);
        o_Interface.f_vAddCommand(8, "float fGetVolume()", false);
        o_Interface.f_vAddCommand(9, "void SetPitch(float)", false);
        o_Interface.f_vAddCommand(10, "void ChangePitch(float)", false);
        o_Interface.f_vAddCommand(11, "float fGetPitch()", false);
        o_Interface.f_vAddCommand(12, "void SetPan(float)", false);
        o_Interface.f_vAddCommand(13, "float fGetPan()", false);
        o_Interface.f_vAddCommand(14, "void vSet2DParams(float,float,float,float)", false);
        o_Interface.f_vAddCommand(15, "void vCommitDeferredSettings()", false);
        FUN_00484280(o_Interface);
    }
    {
        CCmdInterface o_Interface("Res3D");

        o_Interface.f_vAddCommand(16, "void SetPosition(float,float,float)", false);
        o_Interface.f_vAddCommand(17, "void GetPosition(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(18, "void SetSpeed(float,float,float)", false);
        o_Interface.f_vAddCommand(19, "void GetSpeed(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(20, "void SetOrientation(float,float,float,float,float,float)", false);
        o_Interface.f_vAddCommand(21, "void GetOrientation(out float,out float,out float,out float,out float,out float)", false);
        FUN_00484280(o_Interface);
    }
}

/* 0x00484110 */
usnd::CStdCmdInterfaces::~CStdCmdInterfaces()
{
}

/* 0x004841B0 */
CStdCmdInterfaces &usnd::CStdCmdInterfaces::fs_roGetInst(void)
{
    static CStdCmdInterfaces s_oInst;

    return s_oInst;
}

/* 0x00484200 */
CCmdInterface *usnd::CStdCmdInterfaces::f_poGetInterface(const sstring &ro_Name)
{
    smap<sstring, CCmdInterface, less<sstring> >::iterator it = m_oInterfaces.find(ro_Name);

    return it == m_oInterfaces.end() ? 0 : &(*it).second;
}

void usnd::CStdCmdInterfaces::FUN_00484280(const CCmdInterface &ro_Interface)
{
    m_oInterfaces.insert(CStdInterfaceMap::V(ro_Interface.m_oName, ro_Interface));
}
