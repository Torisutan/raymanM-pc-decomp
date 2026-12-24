#include "SND/sndcrolloffparam.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

CRolloffParam usnd::CRolloffParam::ms_DefaultParams(10.0f, 100.0f, -100.0f);

/* 0x0046EE90 */
void usnd::CRolloffParam::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_fSaturationDistance);
    WriteToFlow(ro_Flow, m_fStabilisationDistance);
    WriteToFlow(ro_Flow, m_fStabilisationVolume);
}

/* 0x0046EFC0 */
void usnd::CRolloffParam::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_fSaturationDistance);
    ReadFromFlow(ro_Flow, m_fStabilisationDistance);
    ReadFromFlow(ro_Flow, m_fStabilisationVolume);
}
