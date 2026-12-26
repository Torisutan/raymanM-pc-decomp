#ifndef NET_NETSTL_HPP
#define NET_NETSTL_HPP

#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <memory>
#include <algorithm>
#include <stdexcept>

extern "C"
{
#include "HMU.h"
}

template <class T> class CUnknownAllocator
{
public:
    typedef T         value_type;
    typedef T        *pointer;
    typedef const T  *const_pointer;
    typedef T        &reference;
    typedef const T  &const_reference;
    typedef size_t    size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind
    {
        typedef CUnknownAllocator<U> other;
    };
    CUnknownAllocator(void) {}
    CUnknownAllocator(const CUnknownAllocator<T> &) {}
    ~CUnknownAllocator() {}
    static void *fn_p_vAlloc(size_t uiSize) { return HMU_fn_p_vMalloc(uiSize, 1); }
    static void fn_vFree(void *p_vMem) { if (p_vMem) HMU_fn_vFree(&p_vMem, 1); }
    T *allocate(size_type uiNb, const void * = 0) { return uiNb ? (T *)fn_p_vAlloc(uiNb * sizeof(T)) : 0; }
    void deallocate(T *p_Mem, size_type) { fn_vFree(p_Mem); }
    size_type max_size(void) const { return size_t(-1) / sizeof(T); }
};

namespace _STL
{
template <class _Tp1, class _Tp2> inline CUnknownAllocator<_Tp2> &__stl_alloc_rebind(CUnknownAllocator<_Tp1> &__a, const _Tp2 *) { return (CUnknownAllocator<_Tp2> &)(__a); }
template <class _Tp1, class _Tp2> inline CUnknownAllocator<_Tp2> __stl_alloc_create(const CUnknownAllocator<_Tp1> &, const _Tp2 *) { return CUnknownAllocator<_Tp2>(); }
}

template <class T> class CUnknownVector : public _STL::vector<T, CUnknownAllocator<T> >
{
public:
    CUnknownVector(void) {}
};

template <class K, class T> class CUnknownMap : public _STL::map<K, T, _STL::less<K>, CUnknownAllocator<_STL::pair<const K, T> > >
{
};

template <class T> class CUnknownQueue : public _STL::queue<T, _STL::deque<T, CUnknownAllocator<T> > >
{
};

typedef _STL::basic_string<char, _STL::char_traits<char>, CUnknownAllocator<char> > tdNetString;

#endif
