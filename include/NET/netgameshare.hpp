#ifndef NET_NETGAMESHARE_HPP
#define NET_NETGAMESHARE_HPP

#include <windows.h>
#include <list>

extern "C"
{
void *__stdcall FUN_0049CB30(size_t uiSize);
void __stdcall FUN_0049CB70(void *p_vMem);
}

namespace ExtAlloc
{
class OverrideAllocOperators
{
public:
    OverrideAllocOperators(void) {}
    ~OverrideAllocOperators() {}
    void *operator new(size_t uiSize) { return FUN_0049CB30(uiSize); }
    void operator delete(void *p_vMem) { FUN_0049CB70(p_vMem); }
};

template <class T> class Allocator
{
public:
    typedef T         value_type;
    typedef T        *pointer;
    typedef const T  *const_pointer;
    typedef T        &reference;
    typedef const T  &const_reference;
    typedef size_t    size_type;
    typedef ptrdiff_t difference_type;
    Allocator(void) {}
    Allocator(const Allocator<T> &) {}
    ~Allocator() {}
    T *allocate(size_type uiNb, const void *) { return (T *)FUN_0049CB30(uiNb * sizeof(T)); }
    char *_Charalloc(size_type uiSize) { return (char *)FUN_0049CB30(uiSize); }
    void deallocate(void *p_vMem, size_type) { FUN_0049CB70(p_vMem); }
    void construct(T *p_Mem, const T &r_Value) { new ((void *)p_Mem) T(r_Value); }
    void destroy(T *p_Mem) { p_Mem->~T(); }
    size_type max_size(void) const { return size_t(-1) / sizeof(T); }
};

template <class T> class list : public std::list<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    list(void) {}
};
}

struct CUnknown00000508
{
    char          a128_cTarget[128];
    char          a128_cSender[128];
    int           iUnknown100;
    unsigned char ucType;
    char          a1024_cText[1024];
};

struct CUnknown006276E4
{
    short wNbMessages;
    int   a_iOffsets[1];
};

class CUnknown004AE770 : public ExtAlloc::list<CUnknown00000508>
{
public:
    CUnknown004AE770(const char *szName, int iUnknown98);
    int FUN_004AE8A0(unsigned char ucType, const char *szSender, const char *szText);
    int FUN_004AE9B0(unsigned char ucType, const char *szTarget, char *p_cText, unsigned int uiSize, int bRemove);
    int FUN_004AEB50(void);
    int FUN_004AEBF0(void);
    int FUN_004AEC30(void);
    int FUN_004AED90(void);
    int FUN_004AEE30(unsigned char ucType, const char *szTarget, const char *szSender);

    int    m_bOpen;
    char   m_a128_cName[128];
    HANDLE m_hMapping;
    int    m_iUnknown98;
};

#endif
