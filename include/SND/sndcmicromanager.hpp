#ifndef SND_SNDCMICROMANAGER_HPP
#define SND_SNDCMICROMANAGER_HPP

#include "SND/sndcwavresdata.hpp"
#include "SND/sndc3dparam.hpp"
#include "SND/sndcrolloffparam.hpp"

namespace usnd
{
class CMicrophone;

class CMicrophoneNotifTarget
{
public:
    virtual void fv_vUnknown0(CMicrophone &ro_Microphone) = 0;
    virtual void fv_vUnknown4(CMicrophone &ro_Microphone) = 0;
    virtual void fv_vUnknown8(CMicrophone &ro_Microphone) = 0;
};

struct CMicrophoneNotifTargets : public sset<CMicrophoneNotifTarget *, less<CMicrophoneNotifTarget *> >
{
};

class CMicrophone : public C3DParam
{
public:
    SND_M_UsndNewDelete
    CMicrophone(void);
    virtual ~CMicrophone();
    virtual void fv_vSetPos(float f_X, float f_Y, float f_Z);
    virtual void fv_vSetSpeed(float f_X, float f_Y, float f_Z);
    virtual void fv_vSetOrientation(float f_FrontX, float f_FrontY, float f_FrontZ, float f_TopX, float f_TopY, float f_TopZ);
    CMicrophoneNotifTargets m_oNotifTargets;
};

class CMicroFactoryNotifTarget
{
public:
    virtual void fv_vUnknown0(CMicrophone *po_Microphone) = 0;
    virtual void fv_vUnknown4(CMicrophone *po_Microphone) = 0;
};

struct CMicroFactoryNotifTargets : public sset<CMicroFactoryNotifTarget *, less<CMicroFactoryNotifTarget *> >
{
};

struct CMicrophones : public sset<CMicrophone *, less<CMicrophone *> >
{
};

class CMicroFactory
{
public:
    CMicroFactory(void) {}
    ~CMicroFactory();
    CMicrophone *f_poCreateMicrophone(void);
    bool f_bDeleteMicrophone(CMicrophone *po_Microphone);
    CMicroFactoryNotifTargets m_oNotifTargets;
    CMicrophones              m_oMicrophones;
};

class CMicroManager
{
public:
    CMicroManager(void);
    ~CMicroManager();
    static CMicroManager &fs_roGetInst(void);
    virtual void fv_vConvertParams3Dto2D(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff);
    virtual unsigned int fv_uiGetNbMicrophones(void);
    void f_vConvertParams3Dto2DFor1Micro(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff, CMicrophone *po_Microphone);
    float FUN_00470950(const C3DParam *po_Microphone, const C3DParam &ro_3D);
    CMicroFactory m_oMicrophones;
};
}

#endif
