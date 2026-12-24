#ifndef NET_NETSTRING_HPP
#define NET_NETSTRING_HPP

#include <string.h>
#include "NET/netstl.hpp"

namespace _STL
{
__declspec(dllimport) void __cdecl __stl_throw_length_error(const char *__msg);

inline char *uninitialized_copy(const char *__first, const char *__last, char *__result)
{
    return (char *)__copy_trivial(__first, __last, __result);
}

struct forward_iterator_tag
{
};

inline void distance(const char *__first, const char *__last, ptrdiff_t &__n) { __n += __last - __first; }

template <class _Tp> class _String_base
{
public:
    void _M_allocate_block(size_t __n)
    {
        if ((__n <= (max_size() + 1)) && (__n > 0))
        {
            _M_start = _M_end_of_storage.allocate(__n);
            _M_finish = _M_start;
            _M_end_of_storage._M_data = _M_start + __n;
        }
        else
            _M_throw_length_error();
    }
    void _M_deallocate_block(void) { _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }
    size_t max_size(void) const { return (size_t(-1) / sizeof(_Tp)) - 1; }
    _String_base(const allocator<_Tp> &__a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, (_Tp *)0) {}
    _String_base(const allocator<_Tp> &__a, size_t __n) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, (_Tp *)0) { _M_allocate_block(__n); }
    ~_String_base() { _M_deallocate_block(); }
    void _M_throw_length_error(void) const { __stl_throw_length_error("basic_string"); }
    _Tp                          *_M_start;
    _Tp                          *_M_finish;
    _STLP_alloc_proxy<_Tp *, _Tp> _M_end_of_storage;
};

template <class _CharT> class basic_string : public _String_base<_CharT>
{
public:
    basic_string(void) : _String_base<_CharT>(allocator<_CharT>(), 8) { _M_terminate_string(); }
    basic_string(const _CharT *__s, const allocator<_CharT> &__a = allocator<_CharT>()) : _String_base<_CharT>(__a)
    {
        _M_range_initialize(__s, __s + strlen(__s));
    }
    ~basic_string() {}
    const _CharT *c_str(void) const { return _M_start; }

private:
    void _M_construct_null(_CharT *__p) { *__p = 0; }
    void _M_terminate_string(void) { _M_construct_null(_M_finish); }
    template <class _InputIter> void _M_range_initialize(_InputIter __f, _InputIter __l) { _M_range_initialize(__f, __l, forward_iterator_tag()); }
    template <class _ForwardIter> void _M_range_initialize(_ForwardIter __f, _ForwardIter __l, forward_iterator_tag)
    {
        ptrdiff_t __n = 0;

        distance(__f, __l, __n);
        _M_allocate_block(__n + 1);
        _M_finish = uninitialized_copy(__f, __l, _M_start);
        _M_terminate_string();
    }
};

typedef basic_string<char> string;
}

#endif
