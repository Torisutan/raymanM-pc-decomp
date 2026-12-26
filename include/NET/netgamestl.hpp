#ifndef NET_NETGAMESTL_HPP
#define NET_NETGAMESTL_HPP

#include <stddef.h>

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
}

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>

namespace ExtAlloc
{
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
    template <class U> struct rebind
    {
        typedef Allocator<U> other;
    };
    Allocator(void) {}
    Allocator(const Allocator<T> &) {}
    ~Allocator() {}
    T *allocate(size_type uiNb, const void * = 0) { return (T *)FUN_0049CB30(uiNb * sizeof(T)); }
    void deallocate(T *p_Mem, size_type) { FUN_0049CB70(p_Mem); }
    size_type max_size(void) const { return size_t(-1) / sizeof(T); }
};
}

namespace _STL
{
template <class _Tp1, class _Tp2> inline ExtAlloc::Allocator<_Tp2> &__stl_alloc_rebind(ExtAlloc::Allocator<_Tp1> &__a, const _Tp2 *) { return (ExtAlloc::Allocator<_Tp2> &)(__a); }
template <class _Tp1, class _Tp2> inline ExtAlloc::Allocator<_Tp2> __stl_alloc_create(const ExtAlloc::Allocator<_Tp1> &, const _Tp2 *) { return ExtAlloc::Allocator<_Tp2>(); }
}

namespace ExtAlloc
{
template <class T> class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    vector(void) {}
};

template <class K, class T> class map : public _STL::map<K, T, _STL::less<K>, Allocator<_STL::pair<const K, T> > >, public virtual OverrideAllocOperators
{
public:
    map(void) {}
    explicit map(const _STL::less<K> &r_o) : _STL::map<K, T, _STL::less<K>, Allocator<_STL::pair<const K, T> > >(r_o) {}
};

template <class K> class set : public _STL::set<K, _STL::less<K>, Allocator<K> >, public virtual OverrideAllocOperators
{
public:
    set(void) {}
    set(const set<K> &r_o) : _STL::set<K, _STL::less<K>, Allocator<K> >(r_o) {}
};

template <class T> class list : public _STL::list<T, Allocator<T> >, public virtual OverrideAllocOperators
{
public:
    list(void) {}
    list(const list<T> &r_o) : _STL::list<T, Allocator<T> >(r_o) {}
};
}

template <class T> class clPointerList : public ExtAlloc::list<T>
{
public:
    typedef _STL::list<T, ExtAlloc::Allocator<T> > tList;
    typedef typename tList::iterator iterator;
    typedef typename tList::reverse_iterator reverse_iterator;
    clPointerList(void) {}
    virtual ~clPointerList() { clear(); }
    virtual void clear(void) { erase(begin(), end()); }
    virtual void pop_front(void)
    {
        if (!empty())
        {
            iterator oIt = begin();

            delete *oIt;
            *oIt = NULL;
            tList::pop_front();
        }
    }
    virtual void pop_back(void)
    {
        if (!empty())
        {
            reverse_iterator oIt = rend();

            delete *oIt;
            *oIt = NULL;
            tList::pop_back();
        }
    }
    virtual iterator erase(iterator oIt)
    {
        if (oIt != end())
        {
            delete *oIt;
            *oIt = NULL;
            tList::erase(oIt++);
        }
        return oIt;
    }
    virtual iterator erase(iterator oFirst, iterator oLast)
    {
        iterator oIt = oFirst;

        while (oIt != oLast && oIt != end())
        {
            delete *oIt;
            *oIt = NULL;
            ++oIt;
        }
        return tList::erase(oFirst, oLast);
    }
};

template <class K, class T> class clPointerMap : public ExtAlloc::map<K, T>
{
public:
    typedef _STL::map<K, T, _STL::less<K>, ExtAlloc::Allocator<_STL::pair<const K, T> > > tMap;
    typedef typename tMap::iterator iterator;
    clPointerMap(void) {}
    clPointerMap(const _STL::less<K> &r_o) : ExtAlloc::map<K, T>(r_o) {}
    virtual ~clPointerMap() { clear(); }
    virtual void clear(void) { erase(begin(), end()); }
    virtual iterator erase(iterator oIt)
    {
        if (oIt != end())
        {
            delete (*oIt).second;
            (*oIt).second = NULL;
            tMap::erase(oIt++);
        }
        return oIt;
    }
    virtual int erase(iterator oFirst, iterator oLast)
    {
        int iNb = 0;

        for (iterator oIt = oFirst; oIt != oLast && oIt != end(); ++oIt)
        {
            delete (*oIt).second;
            (*oIt).second = NULL;
            iNb++;
        }
        tMap::erase(oFirst, oLast);
        return iNb;
    }
    virtual void erase(K oKey) { erase(find(oKey)); }
};

#endif
