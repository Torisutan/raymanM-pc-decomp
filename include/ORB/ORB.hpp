#ifndef ORB_ORB_HPP
#define ORB_ORB_HPP

#undef _DLL

#include "NET/netbits.hpp"
#include <list>
#include <math.h>

extern "C"
{
#include "GAM.h"
}

template <class T> class CUnknownList : public _STL::list<T, CUnknownAllocator<T> >
{
public:
    CUnknownList(void) {}
};

class CUnknown00554000 : public CUnknownNetMemory
{
public:
    CUnknown00554000(long lId, long lButtonSet);
    virtual ~CUnknown00554000();
    void FUN_005540A0(unsigned char ucFlag);
    void FUN_005540B0(unsigned char ucFlag);
    bool FUN_005540D0(unsigned char ucFlag);
    float fn_xUnknownInlined1C(void) { return m_xUnknown1C; }
    long             m_lId;
    long             m_lButtonSet;
    unsigned char    m_ucUnknownC;
    float            m_xUnknown10;
    float            m_xAngle;
    float            m_xStartAngle;
    float            m_xUnknown1C;
    float            m_xUnknown20;
    long             m_lFirstPart;
    long             m_lNbParts;
    float            m_xPartAngle;
    char            *m_szName;
    char            *m_szDescription;
    long             m_lUnknown38;
    unsigned char    m_ucStatus;
    long             m_lType;
    long             m_lData;
    void            *m_hUnknown48;
    void            *m_hUnknown4C;
    MTH3D_tdstVector m_stIconBasePoint;
};

class CUnknown00553C10 : public CUnknownNetMemory
{
public:
    CUnknown00553C10(long lId, long lDisc);
    virtual ~CUnknown00553C10();
    CUnknown00554000 *FUN_00553D90(long lId);
    bool              FUN_00553EA0(long lId);
    CUnknown00554000 *FUN_00553F50(void);
    CUnknown00554000 *FUN_00553F70(void);
    CUnknown00554000 *FUN_00553FA0(void);
    CUnknown00554000 *FUN_00553FC0(void);
    CUnknown00554000 *FUN_00553FE0(void);
    long                                     m_lId;
    long                                     m_lDisc;
    float                                    m_xAngle;
    float                                    m_xStartAngle;
    long                                     m_lUnknown14;
    HIE_tdxHandleToSuperObject               m_hSeparator;
    CUnknownList<CUnknown00554000 *>           m_oButtons;
    CUnknownList<CUnknown00554000 *>::iterator m_oIt;
};

class CUnknown005533E0 : public CUnknownNetMemory
{
public:
    CUnknown005533E0(long lId, long lOrbit);
    virtual ~CUnknown005533E0();
    CUnknown00553C10 *FUN_00553590(long lId);
    bool              FUN_005536A0(long lId);
    CUnknown00553C10 *FUN_00553750(void);
    CUnknown00553C10 *FUN_00553770(void);
    CUnknown00553C10 *FUN_005537A0(void);
    CUnknown00553C10 *FUN_005537C0(void);
    CUnknown00553C10 *FUN_005537E0(void);
    void              FUN_00553800(void);
    long                                     m_lId;
    long                                     m_lOrbit;
    long                                     m_lUnknownC;
    float                                    m_xStartAngle;
    HIE_tdxHandleToSuperObject               m_hSkin;
    char                                    *m_szName;
    CUnknown00554000                        *m_poCenter;
    CUnknownList<CUnknown00553C10 *>           m_oButtonSets;
    CUnknownList<CUnknown00553C10 *>::iterator m_oIt;
    MTH2D_tdstVector                         m_a53_stPoint[53];
    MTH2D_tdstVector                         m_a53_stTexture[53];
    MTH2D_tdstVector                         m_a108_stIcon[108];
};

class CUnknown00552FD0 : public CUnknownNetMemory
{
public:
    CUnknown00552FD0(long lId, long lPage);
    virtual ~CUnknown00552FD0();
    CUnknown005533E0 *FUN_00553140(long lId);
    bool              FUN_00553250(long lId);
    CUnknown005533E0 *FUN_00553300(void);
    CUnknown005533E0 *FUN_00553320(void);
    CUnknown005533E0 *FUN_00553350(void);
    CUnknown005533E0 *FUN_00553370(void);
    CUnknown005533E0 *FUN_00553390(void);
    void              FUN_005533B0(void);
    long                                     m_lId;
    long                                     m_lPage;
    long                                     m_lUnknownC;
    float                                    m_xUnknown10;
    CUnknownList<CUnknown005533E0 *>           m_oDiscs;
    CUnknownList<CUnknown005533E0 *>::iterator m_oIt;
};

class CUnknown005540F0 : public CUnknownNetMemory
{
public:
    CUnknown005540F0(long lId, long lBackPage);
    virtual ~CUnknown005540F0();
    CUnknown00552FD0 *FUN_00554170(long lId);
    bool              FUN_00554200(long lId);
    void              FUN_00554230(void);
    long              m_lId;
    long              m_lBackPage;
    char             *m_szName;
    long              m_lUnknown10;
    void             *m_hCamera;
    void             *m_hTarget;
    void             *m_hCenter;
    void             *m_hSide;
    CUnknown00552FD0 *m_poOrbit;
};

class CUnknown00552F40 : public CUnknownNetMemory
{
public:
    CUnknown00552F40(long lId);
    virtual ~CUnknown00552F40();
    void FUN_00552FA0(unsigned char ucFlag);
    void FUN_00552FB0(unsigned char ucFlag);
    long             m_lId;
    long             m_lUnknown8;
    char            *m_szName;
    MTH3D_tdstVector m_stTopLeft;
    MTH3D_tdstVector m_stBottomRight;
    unsigned char    m_ucStatus;
};

class CUnknown00550E90
{
public:
    CUnknown00550E90(void);
    virtual ~CUnknown00550E90();
    bool FUN_00551630(long lId, long lBackPage);
    bool FUN_00551730(long lId);
    bool FUN_005517C0(long lId);
    bool FUN_005518C0(long lId);
    bool FUN_00551940(long lId);
    bool FUN_00551A10(long lId);
    bool FUN_00551AE0(long lId);
    bool FUN_00551BB0(long lId);
    bool FUN_00551CD0(long lId);
    bool FUN_00551DA0(long lId);
    bool FUN_00551EB0(long lId);
    bool FUN_00551F80(long lId);
    bool FUN_00552030(long lId);
    bool FUN_00552100(long lId);
    bool FUN_00552190(long lId);
    bool FUN_005521E0(long lId);
    bool FUN_00552230(long lId);
    bool FUN_00552280(long lId);
    bool FUN_005522D0(long lId);
    bool FUN_00552320(long lId);
    HIE_tdxHandleToSuperObject FUN_00552370(void);
    CUnknown00552F40 *FUN_005523B0(void);
    CUnknown00552F40 *FUN_005523D0(void);
    CUnknown00552F40 *FUN_00552420(void);
    CUnknown00552F40 *FUN_00552470(void);
    CUnknownMap<long, CUnknown005540F0 *>      m_oPages;
    CUnknownMap<long, CUnknown00552FD0 *>      m_oOrbits;
    CUnknownMap<long, CUnknown005533E0 *>      m_oDiscs;
    CUnknownMap<long, CUnknown00553C10 *>      m_oButtonSets;
    CUnknownMap<long, CUnknown00554000 *>      m_oButtons;
    CUnknownMap<long, CUnknown00552F40 *>      m_oWindows;
    CUnknown005540F0                        *m_poPage;
    CUnknown00552FD0                        *m_poOrbit;
    CUnknown005533E0                        *m_poDisc;
    CUnknown00553C10                        *m_poButtonSet;
    CUnknown00554000                        *m_poButton;
    CUnknown00552F40                        *m_poWindow;
    CUnknownList<HIE_tdxHandleToSuperObject> m_oKilled;
    void                                    *m_hUnknown68;
    void                                    *m_hUnknown6C;
    void                                    *m_hUnknown70;
    void                                    *m_hUnknown74;
    void                                    *m_hUnknown78;
    void                                    *m_hUnknown7C;
    void                                    *m_hUnknown80;
    void                                    *m_hUnknown84;
    void                                    *m_hUnknown88;
    long                                     m_lUnknown8C;
    long                                     m_lUnknown90;
    unsigned long                            m_ulFrame;
};

class CUnknownOrbId
{
public:
    CUnknownOrbId(long lId) : m_lId(lId) {}
    template <class T> bool operator()(T *po_Element) const { return po_Element->m_lId == m_lId; }
    long m_lId;
};

extern CUnknown00550E90 *g_poUnknown00766208;

#endif
