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

template <class _Tp> inline _Tp *__copy(_Tp *__first, _Tp *__last, _Tp *__result)
{
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n)
    {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}

template <class _Tp> inline _Tp *copy(_Tp *__first, _Tp *__last, _Tp *__result) { return __copy(__first, __last, __result); }

inline unsigned char *copy(unsigned char *__first, unsigned char *__last, unsigned char *__result) { return (unsigned char *)__copy_trivial(__first, __last, __result); }
inline unsigned char *uninitialized_copy(const unsigned char *__first, const unsigned char *__last, unsigned char *__result) { return (unsigned char *)__copy_trivial(__first, __last, __result); }

inline void *__copy_trivial_backward(const void *__first, const void *__last, void *__result)
{
    const ptrdiff_t _Num = (const char *)__last - (const char *)__first;

    return (_Num > 0) ? memmove((char *)__result - _Num, __first, _Num) : __result;
}

inline void fill(unsigned char *__first, unsigned char *__last, const unsigned char &__value)
{
    unsigned char __tmp = __value;

    memset(__first, __tmp, __last - __first);
}
inline unsigned char *uninitialized_fill_n(unsigned char *__first, size_t __n, const unsigned char &__value)
{
    fill(__first, __first + __n, __value);
    return __first + __n;
}

template <class _Size, class _Tp> inline _Tp *fill_n(_Tp *__first, _Size __n, const _Tp &__value)
{
    for (; __n > 0; --__n, ++__first)
        *__first = __value;
    return __first;
}

struct __true_type
{
};
struct __false_type
{
};

template <int _Is> struct __bool2type
{
    typedef __true_type _Ret;
};
template <> struct __bool2type<0>
{
    typedef __false_type _Ret;
};

struct __two_bytes
{
    char __c[2];
};
char        __is_plain(const unsigned char *);
char        __is_plain(const unsigned long *);
__two_bytes __is_plain(...);
template <class _Tp> char        __is_pointer(_Tp *const *);
__two_bytes __is_pointer(...);

template <class _Tp> struct __type_traits
{
    typedef typename __bool2type<(sizeof(__is_plain((_Tp *)0)) == 1 || sizeof(__is_pointer((_Tp *)0)) == 1)>::_Ret is_POD_type;
};

template <class _Tp> inline void _Destroy(_Tp *__pointer) { __pointer->~_Tp(); }

template <class _ForwardIterator> inline void __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, __false_type)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}

template <class _ForwardIterator> inline void __destroy_aux(_ForwardIterator, _ForwardIterator, __true_type) {}

template <class _InputIter, class _ForwardIter> inline _ForwardIter __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, __false_type)
{
    _ForwardIter __cur = __result;
    try
    {
        for (; __first != __last; ++__first, ++__cur)
            _Construct(&*__cur, *__first);
        return __cur;
    }
    catch (...)
    {
        __destroy_aux(__result, __cur, __false_type());
        throw;
    }
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp> inline _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp &__x, __false_type)
{
    _ForwardIter __cur = __first;
    try
    {
        for (; __n > 0; --__n, ++__cur)
            _Construct(&*__cur, __x);
        return __cur;
    }
    catch (...)
    {
        __destroy_aux(__first, __cur, __false_type());
        throw;
    }
    return __cur;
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

template <class _Tp1, class _Tp2> inline allocator<_Tp2> &__stl_alloc_rebind(allocator<_Tp1> &__a, const _Tp2 *) { return (allocator<_Tp2> &)(__a); }

template <class _Value, class _Tp> class _STLP_alloc_proxy : public allocator<_Tp>
{
public:
    _STLP_alloc_proxy(const allocator<_Tp> &__a, _Value __p) : allocator<_Tp>(__a), _M_data(__p) {}
    _Tp *allocate(size_t __n) { return __stl_alloc_rebind(static_cast<allocator<_Tp> &>(*this), (_Tp *)0).allocate(__n); }
    void deallocate(_Tp *__p, size_t __n) { __stl_alloc_rebind(static_cast<allocator<_Tp> &>(*this), (_Tp *)0).deallocate(__p, __n); }
    _Value _M_data;
};

template <class _Tp> class _Vector_base
{
public:
    _Vector_base(const allocator<_Tp> &__a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, (_Tp *)0) {}
    _Vector_base(size_t __n, const allocator<_Tp> &__a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, (_Tp *)0)
    {
        _M_start = _M_end_of_storage.allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + __n;
    }
    ~_Vector_base()
    {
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
    typedef typename __type_traits<_Tp>::is_POD_type _IsPODType;
    vector(void) : _Vector_base<_Tp>(allocator<_Tp>()) {}
    vector(const vector<_Tp> &__x) : _Vector_base<_Tp>(__x.size(), __x.get_allocator()) { _M_finish = uninitialized_copy(__x._M_start, __x._M_finish, _M_start); }
    ~vector() {}
    allocator<_Tp> get_allocator(void) const { return allocator<_Tp>((const allocator<_Tp> &)_M_end_of_storage); }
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
            _M_insert_overflow(_M_finish, __x, _IsPODType(), 1UL, true);
    }
    iterator erase(iterator __first, iterator __last)
    {
        pointer __i = copy(__last, _M_finish, __first);

        _M_finish = __i;
        return __first;
    }
    void insert(iterator __pos, size_type __n, const _Tp &__x) { _M_fill_insert(__pos, __n, __x); }
    void resize(size_type __new_size, const _Tp &__x)
    {
        if (__new_size < size())
            erase(begin() + __new_size, end());
        else
            insert(end(), __new_size - size(), __x);
    }
    void resize(size_type __new_size) { resize(__new_size, _Tp()); }
    void _M_fill_insert(iterator __position, size_type __n, const _Tp &__x);
    void clear(void) { erase(begin(), end()); }
    void _M_insert_overflow(pointer __position, const _Tp &__x, __false_type, size_type __fill_len, bool __atend = false)
    {
        const size_type __old_size = size();
        const size_type __len = __old_size + max(__old_size, __fill_len);
        pointer         __new_start = _M_end_of_storage.allocate(__len);
        pointer         __new_finish = __new_start;

        try
        {
            __new_finish = __uninitialized_copy(_M_start, __position, __new_start, __false_type());
            if (__fill_len == 1)
            {
                _Construct(__new_finish, __x);
                ++__new_finish;
            }
            else
                __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
            if (!__atend)
                __new_finish = __uninitialized_copy(__position, _M_finish, __new_finish, __false_type());
        }
        catch (...)
        {
            __destroy_aux(__new_start, __new_finish, __false_type());
            _M_end_of_storage.deallocate(__new_start, __len);
            throw;
        }
        _M_clear();
        _M_set(__new_start, __new_finish, __new_start + __len);
    }
    void _M_insert_overflow(pointer __position, const _Tp &__x, __true_type, size_type __fill_len, bool __atend = false)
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
    void _M_clear(void)
    {
        __destroy_aux(_M_start, _M_finish, _IsPODType());
        _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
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

template <class _Tp> void vector<_Tp>::_M_fill_insert(_Tp *__position, size_t __n, const _Tp &__x)
{
    if (__n != 0)
    {
        if (size_type(_M_end_of_storage._M_data - _M_finish) >= __n)
        {
            _Tp             __x_copy = __x;
            const size_type __elems_after = _M_finish - __position;
            pointer         __old_finish = _M_finish;

            if (__elems_after > __n)
            {
                __copy_trivial(_M_finish - __n, _M_finish, _M_finish);
                _M_finish += __n;
                __copy_trivial_backward(__position, __old_finish - __n, __old_finish);
                fill(__position, __position + __n, __x_copy);
            }
            else
            {
                uninitialized_fill_n(_M_finish, __n - __elems_after, __x_copy);
                _M_finish += __n - __elems_after;
                __copy_trivial(__position, __old_finish, _M_finish);
                _M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        }
        else
            _M_insert_overflow(__position, __x, _IsPODType(), __n);
    }
}
}

#endif
