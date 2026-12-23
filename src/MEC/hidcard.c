#include "MEC.h"
#include "MEC/hIdCard.h"
#include "MEC/mbase.h"

/* 0x00539450 */
DNM_tdstReport* DNM_p_stReportDefaultInit(DNM_tdstReport* _p_stReport)
{
    memset(_p_stReport, 0, 0x16C);
    return _p_stReport;
}
