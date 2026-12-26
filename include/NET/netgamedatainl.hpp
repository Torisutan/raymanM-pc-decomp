#ifndef NET_NETGAMEDATAINL_HPP
#define NET_NETGAMEDATAINL_HPP

inline void clDataStr::fv_vPrint(void)
{
    printf("\"%s\" ", c_str());
}

inline void clDataStr::fv_vPrintShort(_STL::ostream &r_oStream) const
{
    r_oStream << '"' << *this << "\" ";
}

inline int clDataStr::fv_iGetSize(void)
{
    return size();
}

inline clDataStr::~clDataStr()
{
}

inline int clDataBin::fv_iGetSize(void)
{
    return size();
}

inline void clDataBin::clear(void)
{
    erase(begin(), end());
}

inline clDataBin::~clDataBin()
{
}

inline void clDataLong::fv_vPrint(void)
{
    printf(" L%d ", m_lValue);
}

inline void clDataLong::fv_vPrintShort(_STL::ostream &r_oStream) const
{
    r_oStream << " L" << m_lValue << " ";
}

inline int clDataLong::fv_iGetSize(void)
{
    return sizeof(m_lValue);
}

inline clDataLong::~clDataLong()
{
}

#endif
