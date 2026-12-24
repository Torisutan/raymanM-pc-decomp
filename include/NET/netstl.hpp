#ifndef NET_NETSTL_HPP
#define NET_NETSTL_HPP

#include <stddef.h>
#include <string.h>

extern "C"
{
#include "HMU.h"
}

inline void *operator new(size_t, void *p_vPlace) { return p_vPlace; }

namespace _STL
{
struct __unknown_alloc
{
    static void *allocate(size_t __n) { return HMU_fn_p_vMalloc(__n, 1); }
    static void deallocate(void *__p) { if (__p) HMU_fn_vFree(&__p, 1); }
};

template <class _Tp> inline const _Tp &max(const _Tp &__a, const _Tp &__b) { return __a < __b ? __b : __a; }

template <class _T1, class _T2> inline void _Construct(_T1 *__p, const _T2 &__value) { new (__p) _T1(__value); }

inline void *__copy_trivial(const void *__first, const void *__last, void *__result)
{
    return (__last == __first) ? __result : ((char *)memmove(__result, __first, ((const char *)__last - (const char *)__first))) + ((const char *)__last - (const char *)__first);
}

template <class _Size, class _Tp> inline _Tp *fill_n(_Tp *__first, _Size __n, const _Tp &__value)
{
    for (; __n > 0; --__n, ++__first)
        *__first = __value;
    return __first;
}

template <class _Tp> class allocator
{
public:
    allocator(void) {}
    allocator(const allocator<_Tp> &) {}
    ~allocator() {}
    _Tp *allocate(size_t __n) { return __n ? (_Tp *)__unknown_alloc::allocate(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp *__p, size_t) { __unknown_alloc::deallocate(__p); }
};

template <class _Value, class _Tp> class _STLP_alloc_proxy : public allocator<_Tp>
{
public:
    _STLP_alloc_proxy(const allocator<_Tp> &__a, _Value __p) : allocator<_Tp>(__a), _M_data(__p) {}
    _Value _M_data;
};

template <class _Tp> class _Vector_base
{
public:
    _Vector_base(const allocator<_Tp> &__a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, (_Tp *)0) {}
    ~_Vector_base()
    {
        if (_M_start != 0)
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
    _Tp                          *_M_start;
    _Tp                          *_M_finish;
    _STLP_alloc_proxy<_Tp *, _Tp> _M_end_of_storage;
};

template <class _Tp> class vector : public _Vector_base<_Tp>
{
public:
    typedef _Tp         value_type;
    typedef value_type *pointer;
    typedef value_type *iterator;
    typedef size_t      size_type;
    explicit vector(const allocator<_Tp> &__a = allocator<_Tp>()) : _Vector_base<_Tp>(__a) {}
    ~vector() {}
    iterator begin(void) { return _M_start; }
    iterator end(void) { return _M_finish; }
    size_type size(void) const { return size_type(_M_finish - _M_start); }
    size_type capacity(void) const { return size_type(_M_end_of_storage._M_data - _M_start); }
    bool empty(void) const { return _M_start == _M_finish; }
    value_type &operator[](size_type __n) { return *(begin() + __n); }
    void reserve(size_type __n)
    {
        if (capacity() < __n)
        {
            const size_type __old_size = size();
            pointer         __tmp;

            if (_M_start)
            {
                __tmp = _M_allocate_and_copy(__n, _M_start, _M_finish);
                _M_clear();
            }
            else
                __tmp = _M_end_of_storage.allocate(__n);
            _M_set(__tmp, __tmp + __old_size, __tmp + __n);
        }
    }
    void push_back(const _Tp &__x)
    {
        if (_M_finish != _M_end_of_storage._M_data)
        {
            _Construct(_M_finish, __x);
            ++_M_finish;
        }
        else
            _M_insert_overflow(_M_finish, __x, 1UL, true);
    }
    void _M_insert_overflow(pointer __position, const _Tp &__x, size_type __fill_len, bool __atend = false)
    {
        const size_type __old_size = size();
        const size_type __len = __old_size + max(__old_size, __fill_len);
        pointer         __new_start = _M_end_of_storage.allocate(__len);
        pointer         __new_finish = (pointer)__copy_trivial(_M_start, __position, __new_start);

        __new_finish = fill_n(__new_finish, __fill_len, __x);
        if (!__atend)
            __new_finish = (pointer)__copy_trivial(__position, _M_finish, __new_finish);
        _M_clear();
        _M_set(__new_start, __new_finish, __new_start + __len);
    }
    pointer _M_allocate_and_copy(size_type __n, const _Tp *__first, const _Tp *__last);
    void _M_clear(void) { _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        _M_start = __s;
        _M_finish = __f;
        _M_end_of_storage._M_data = __e;
    }
};

template <class _Tp> _Tp *vector<_Tp>::_M_allocate_and_copy(size_type __n, const _Tp *__first, const _Tp *__last)
{
    pointer __result = _M_end_of_storage.allocate(__n);

    try
    {
        __copy_trivial(__first, __last, __result);
        return __result;
    }
    catch (...)
    {
        _M_end_of_storage.deallocate(__result, __n);
        throw;
    }
}
}

#endif
