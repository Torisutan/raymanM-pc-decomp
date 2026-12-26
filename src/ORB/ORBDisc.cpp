#include "ORB/ORB.hpp"

CUnknown005533E0::CUnknown005533E0(long lId, long lOrbit)
{
    m_lId = lId;
    m_lOrbit = lOrbit;
    m_lUnknownC = 0;
    m_xStartAngle = 0.0f;
    m_hSkin = NULL;
    m_szName = NULL;
    m_poCenter = new CUnknown00554000(0, 0);
    m_poCenter->m_ucUnknownC = 1;
    m_poCenter->m_ucStatus = 1;
}

CUnknown005533E0::~CUnknown005533E0()
{
    CUnknownList<CUnknown00553C10 *>::iterator oIt;

    delete m_poCenter;
    for (oIt = m_oButtonSets.begin(); oIt != m_oButtonSets.end(); ++oIt)
        delete *oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553590(long lId)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CUnknown00553C10 *>::iterator oIt = _STL::find_if(m_oButtonSets.begin(), oEnd, CUnknownOrbId(lId));

    CUnknown00553C10 *po_New;

    if (oIt == oEnd)
    {
        po_New = new CUnknown00553C10(lId, m_lId);
        m_oButtonSets.push_back(po_New);
        return po_New;
    }
    return NULL;
}

bool CUnknown005533E0::FUN_005536A0(long lId)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CUnknown00553C10 *>::iterator oIt = _STL::find_if(m_oButtonSets.begin(), oEnd, CUnknownOrbId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oButtonSets.erase(oIt);
        return true;
    }
    return false;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553750(void)
{
    m_oIt = m_oButtonSets.begin();
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553770(void)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537A0(void)
{
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537C0(void)
{
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537E0(void)
{
    m_oIt = m_oButtonSets.end();
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

void CUnknown005533E0::FUN_00553800(void)
{
    CUnknownList<CUnknown00553C10 *>::iterator oSet;
    CUnknownList<CUnknown00554000 *>::iterator oIt;
    float                                      xAngle = m_xStartAngle;
    float                                      xSum = 0.0f;
    float                                      xScale;
    float                                      xButton;
    long                                       lButton;
    long                                       l = 0;
    long                                       lFirst = 0;
    long                                       lPoint = 1;
    long                                       lIcon = 4;

    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
            xSum += (*oIt)->m_xUnknown10;
    }
    xScale = 2.0f * MTH_C_Pi / xSum;
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        (*oSet)->m_xStartAngle = xAngle;
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            (*oIt)->m_xStartAngle = xAngle;
            xButton = xScale * (*oIt)->m_xUnknown10;
            (*oIt)->m_xAngle = xButton;
            lButton = (long)(xButton * (26.0f / (2.0f * MTH_C_Pi)));
            xAngle += xButton;
            (*oIt)->m_lNbParts = lButton;
            l += lButton;
        }
        (*oSet)->m_xAngle = xAngle - (*oSet)->m_xStartAngle;
    }
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end() && l < 26; ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end() && l < 26; ++oIt)
        {
            (*oIt)->m_lNbParts++;
            l++;
        }
    }
    m_a53_stPoint[0].xX = 0.0f;
    m_a53_stPoint[0].xY = 0.0f;
    m_a53_stTexture[0].xX = 0.5f;
    m_a53_stTexture[0].xY = 0.5f;
    m_a108_stIcon[0].xX = -m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[0].xY = m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[1].xX = m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[1].xY = m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[2].xX = m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[2].xY = -m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[3].xX = -m_poCenter->fn_xUnknownInlined1C();
    m_a108_stIcon[3].xY = -m_poCenter->fn_xUnknownInlined1C();
    m_poCenter->m_stIconBasePoint.xX = 0.0f;
    m_poCenter->m_stIconBasePoint.xY = -m_poCenter->fn_xUnknownInlined1C();
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            float xPart;
            float xMiddle;
            float xRadius;
            float xX;
            float xY;

            (*oIt)->m_lFirstPart = lFirst;
            (*oIt)->m_xPartAngle = (*oIt)->m_xAngle / (*oIt)->m_lNbParts;
            xPart = (*oIt)->m_xStartAngle;
            xMiddle = (*oIt)->m_xAngle * 0.5f;
            xMiddle += xPart;
            xRadius = (*oIt)->m_xUnknown20 * (1.35f - 0.4f);
            xRadius += 0.4f;
            xX = (float)sin(xMiddle);
            xX *= xRadius;
            xY = (float)cos(xMiddle);
            xY *= xRadius;
            m_a108_stIcon[lIcon].xX = xX - (*oIt)->fn_xUnknownInlined1C();
            m_a108_stIcon[lIcon].xY = xY + (*oIt)->fn_xUnknownInlined1C();
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX + (*oIt)->fn_xUnknownInlined1C();
            m_a108_stIcon[lIcon].xY = xY + (*oIt)->fn_xUnknownInlined1C();
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX + (*oIt)->fn_xUnknownInlined1C();
            m_a108_stIcon[lIcon].xY = xY - (*oIt)->fn_xUnknownInlined1C();
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX - (*oIt)->fn_xUnknownInlined1C();
            m_a108_stIcon[lIcon].xY = xY - (*oIt)->fn_xUnknownInlined1C();
            lIcon++;
            (*oIt)->m_stIconBasePoint.xX = xX;
            (*oIt)->m_stIconBasePoint.xY = xY - (*oIt)->fn_xUnknownInlined1C();
            for (l = 0; l < (*oIt)->m_lNbParts; l++)
            {
                float xSin = (float)sin(xPart);
                float xCos = (float)cos(xPart);

                m_a53_stPoint[lPoint].xX = xSin * 0.4f;
                m_a53_stPoint[lPoint].xY = xCos * 0.4f;
                if ((lFirst + l) / 2 * 2 == lFirst + l)
                {
                    m_a53_stTexture[lPoint].xX = 0.0f;
                    m_a53_stTexture[lPoint].xY = 1.0f;
                }
                else
                {
                    m_a53_stTexture[lPoint].xX = 1.0f;
                    m_a53_stTexture[lPoint].xY = 1.0f;
                }
                lPoint++;
                m_a53_stPoint[lPoint].xX = xSin * 1.35f;
                m_a53_stPoint[lPoint].xY = xCos * 1.35f;
                if ((lFirst + l) / 2 * 2 == lFirst + l)
                {
                    m_a53_stTexture[lPoint].xX = 0.0f;
                    m_a53_stTexture[lPoint].xY = 0.0f;
                }
                else
                {
                    m_a53_stTexture[lPoint].xX = 1.0f;
                    m_a53_stTexture[lPoint].xY = 0.0f;
                }
                lPoint++;
                xPart += (*oIt)->m_xPartAngle;
            }
            lFirst += (*oIt)->m_lNbParts;
        }
    }
}
