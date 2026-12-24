#ifndef SND_STLEXCEPT_HPP
#define SND_STLEXCEPT_HPP

#include <string.h>
#include <stdexcpt.h>

namespace _STL
{

struct __node_alloc
{
    static void *allocate(size_t __n);
    static void deallocate(void *__p, size_t __n);
};

template <class _Tp> class allocator
{
public:
    allocator() {}
    allocator(const allocator<_Tp> &) {}
    static _Tp *allocate(size_t __n) { return __n == 0 ? 0 : (_Tp *)__node_alloc::allocate(__n * sizeof(_Tp)); }
    static void deallocate(_Tp *__p, size_t __n) { if (__p != 0) __node_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

template <class _Tp, class _Alloc> class _String_base
{
public:
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;

    size_t max_size() const { return (size_t(-1) / sizeof(_Tp)) - 1; }
    void _M_allocate_block(size_t __n)
    {
        if (__n <= max_size())
        {
            _M_start = _Alloc::allocate(__n);
            _M_finish = _M_start;
            _M_end_of_storage = _M_start + __n;
        }
        else
            _M_throw_length_error();
    }
    void _M_deallocate_block() { _Alloc::deallocate(_M_start, _M_end_of_storage - _M_start); }
    _String_base(const _Alloc &) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~_String_base() { _M_deallocate_block(); }
    void _M_throw_length_error() const;
};

template <class _CharT, class _Alloc> class basic_string : public _String_base<_CharT, _Alloc>
{
public:
    basic_string(const _CharT *__s, const _Alloc &__a = _Alloc()) : _String_base<_CharT, _Alloc>(__a)
    {
        _M_range_initialize(__s, __s + strlen(__s));
    }
    ~basic_string() {}
    void _M_construct_null(_CharT *__p)
    {
        try
        {
            *__p = 0;
        }
        catch (...)
        {
            throw;
        }
    }
    void _M_terminate_string()
    {
        try
        {
            _M_construct_null(_M_finish);
        }
        catch (...)
        {
            throw;
        }
    }
    static _CharT *_S_copy(const _CharT *__f, const _CharT *__l, _CharT *__r)
    {
        memmove(__r, __f, __l - __f);
        return __r + (__l - __f);
    }
    void _M_range_initialize(const _CharT *__f, const _CharT *__l)
    {
        size_t __n = __l - __f;

        _M_allocate_block(__n + 1);
        _M_finish = _S_copy(__f, __l, _M_start);
        _M_terminate_string();
    }
    const _CharT *c_str() const { return _M_start; }
};

typedef basic_string<char, allocator<char> > string;

class __Named_exception : public exception
{
public:
    __Named_exception(const string &__str)
    {
        strncpy(_M_name, __str.c_str(), _S_bufsize);
        _M_name[_S_bufsize - 1] = '\0';
    }
    const char *what() const { return _M_name; }

private:
    enum { _S_bufsize = 256 };
    char _M_name[_S_bufsize];
};

class logic_error : public __Named_exception
{
public:
    logic_error(const string &__s) : __Named_exception(__s) {}
};

class length_error : public logic_error
{
public:
    length_error(const string &__arg) : logic_error(__arg) {}
};

class out_of_range : public logic_error
{
public:
    out_of_range(const string &__arg) : logic_error(__arg) {}
};

template <class _Tp, class _Alloc> void _String_base<_Tp, _Alloc>::_M_throw_length_error() const
{
    throw length_error(string("basic_string"));
}
}

#endif
