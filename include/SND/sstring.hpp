#ifndef SND_SSTRING_HPP
#define SND_SSTRING_HPP

#include <string.h>
#include "SND/smap.hpp"
#include "SND/stlexcept.hpp"

namespace usnd
{
inline char *_S_copy(const char *czFirst, const char *czLast, char *czResult)
{
    memmove(czResult, czFirst, czLast - czFirst);
    return czResult + (czLast - czFirst);
}

template <class T> struct schar_traits
{
    static size_t length(const T *czString) { return strlen(czString); }
    static T *move(T *czTo, const T *czFrom, size_t uiCount) { memmove(czTo, czFrom, uiCount * sizeof(T)); return czTo; }
    static T *copy(T *czTo, const T *czFrom, size_t uiCount) { memcpy(czTo, czFrom, uiCount * sizeof(T)); return czTo; }
    static void assign(T &ro_To, const T &ro_From) { ro_To = ro_From; }
    static int compare(const T *czLeft, const T *czRight, size_t uiCount) { return memcmp(czLeft, czRight, uiCount); }
};
inline void destroy(char *, char *) {}

struct sequal_char
{
    bool operator()(const char &ro_A, const char &ro_B) const { return ro_A == ro_B; }
};

template <class I1, class I2, class P> I1 ssearch(I1 o_First1, I1 o_Last1, I2 o_First2, I2 o_Last2, P o_Pred)
{
    if (o_First1 == o_Last1 || o_First2 == o_Last2)
        return o_First1;

    I2 o_Tmp(o_First2);
    ++o_Tmp;
    if (o_Tmp == o_Last2)
    {
        while (o_First1 != o_Last1 && !o_Pred(*o_First1, *o_First2))
            ++o_First1;
        return o_First1;
    }

    I2 o_P1, o_P;

    o_P1 = o_First2;
    ++o_P1;

    I1 o_Current = o_First1;

    while (o_First1 != o_Last1)
    {
        while (o_First1 != o_Last1)
        {
            if (o_Pred(*o_First1, *o_First2))
                break;
            ++o_First1;
        }
        while (o_First1 != o_Last1 && !o_Pred(*o_First1, *o_First2))
            ++o_First1;
        if (o_First1 == o_Last1)
            return o_Last1;

        o_P = o_P1;
        o_Current = o_First1;
        if (++o_Current == o_Last1)
            return o_Last1;

        while (o_Pred(*o_Current, *o_P))
        {
            if (++o_P == o_Last2)
                return o_First1;
            if (++o_Current == o_Last1)
                return o_Last1;
        }

        ++o_First1;
    }
    return o_First1;
}

template <class T> inline const T &smax(const T &ro_A, const T &ro_B) { return ro_A < ro_B ? ro_B : ro_A; }
template <class T> inline const T &smin(const T &ro_A, const T &ro_B) { return ro_B < ro_A ? ro_B : ro_A; }

const size_t &FUN_0046E190(const size_t &ro_A, const size_t &ro_B);

template <class T, class A> struct ssimple_alloc
{
    static T *allocate(size_t uiCount) { return 0 == uiCount ? (T *)0 : (T *)salloc::allocate(uiCount * sizeof(T)); }
    static void deallocate(T *poPtr, size_t uiCount) { if (0 != uiCount) salloc::deallocate(poPtr, uiCount * sizeof(T)); }
};

template <class T, class A> struct sstring_base
{
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;

    static T *_M_allocate(size_t uiCount) { return ssimple_alloc<T, A>::allocate(uiCount); }
    void _M_deallocate(T *poPtr, size_t uiCount)
    {
        if (poPtr)
            ssimple_alloc<T, A>::deallocate(poPtr, uiCount);
    }
    static size_t max_size(void) { return (size_t)-1 / sizeof(T) - 1; }
    void _M_allocate_block(size_t uiSize)
    {
        if (uiSize <= max_size())
        {
            _M_start = _M_allocate(uiSize);
            _M_finish = _M_start;
            _M_end_of_storage = _M_start + uiSize;
        }
        else
            _M_throw_length_error();
    }
    void _M_deallocate_block(void)
    {
        _M_deallocate(_M_start, _M_end_of_storage - _M_start);
    }
    sstring_base(const A &ro_Alloc) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    sstring_base(const A &ro_Alloc, size_t uiSize) : _M_start(0), _M_finish(0), _M_end_of_storage(0) { _M_allocate_block(uiSize); }
    A get_allocator(void) const { return A(); }
    ~sstring_base() { _M_deallocate_block(); }
    void _M_throw_length_error(void) const
    {
        _STL::string o_Text("basic_string");

        throw _STL::length_error(o_Text);
    }
    void _M_throw_out_of_range(void) const
    {
        throw _STL::out_of_range("basic_string");
    }
};

template <class T, class A> struct sbasic_string : public sstring_base<T, A>
{
    explicit sbasic_string(const A &ro_Alloc = A()) : sstring_base<T, A>(ro_Alloc, 8) { _M_terminate_string(); }
    sbasic_string(const T *czString, const A &ro_Alloc = A()) : sstring_base<T, A>(ro_Alloc) { _M_range_initialize(czString, czString + schar_traits<T>::length(czString)); }
    sbasic_string(const sbasic_string &ro_String) : sstring_base<T, A>(ro_String.get_allocator()) { _M_range_initialize(ro_String.begin(), ro_String.end()); }
    ~sbasic_string() { destroy(_M_start, _M_finish + 1); }

    friend bool operator<(const sbasic_string &ro_Left, const sbasic_string &ro_Right) { return _M_compare(ro_Left.begin(), ro_Left.end(), ro_Right.begin(), ro_Right.end()) < 0; }
    A get_allocator(void) const { return sstring_base<T, A>::get_allocator(); }
    T *begin(void) const { return _M_start; }
    T *end(void) const { return _M_finish; }
    size_t size(void) const { return _M_finish - _M_start; }
    size_t capacity(void) const { return (_M_end_of_storage - _M_start) - 1; }
    T &at(size_t uiPos)
    {
        if (uiPos >= size())
            _M_throw_out_of_range();
        return *(_M_start + uiPos);
    }
    bool empty(void) const { return _M_start == _M_finish; }
    const T *c_str(void) const { return _M_start; }
    const T *data(void) const { return _M_start; }
    void _M_construct_null(T *p_oPos)
    {
        try
        {
            *p_oPos = 0;
        }
        catch (...)
        {
            throw;
        }
    }
    void _M_terminate_string(void)
    {
        try
        {
            _M_construct_null(_M_finish);
        }
        catch (...)
        {
            destroy(_M_start, _M_finish);
            throw;
        }
    }
    void _M_range_initialize(const T *czFirst, const T *czLast)
    {
        size_t uiSize = czLast - czFirst;

        _M_allocate_block(uiSize + 1);
        _M_finish = _S_copy(czFirst, czLast, _M_start);
        _M_terminate_string();
    }
    sbasic_string &operator=(const sbasic_string &ro_String)
    {
        if (&ro_String != this)
            assign(ro_String.begin(), ro_String.end());
        return *this;
    }
    sbasic_string &operator=(const T *czString) { return assign(czString, czString + schar_traits<T>::length(czString)); }
    sbasic_string &assign(const T *czFirst, const T *czLast);
    sbasic_string &assign(const T *czString) { return assign(czString, czString + schar_traits<T>::length(czString)); }
    T *erase(T *czFirst, T *czLast)
    {
        if (czFirst != czLast)
        {
            schar_traits<T>::move(czFirst, czLast, (_M_finish - czLast) + 1);
            T *czFinish = _M_finish - (czLast - czFirst);
            destroy(czFinish + 1, _M_finish + 1);
            _M_finish = czFinish;
        }
        return czFirst;
    }
    sbasic_string &erase(size_t uiPos = 0, size_t uiCount = (size_t)-1)
    {
        if (uiPos > size())
            _M_throw_out_of_range();
        erase(_M_start + uiPos, _M_start + (uiPos + FUN_0046E190(uiCount, size() - uiPos)));
        return *this;
    }
    size_t find(const sbasic_string &ro_String, size_t uiPos = 0) const
    {
        const T *czString = ro_String._M_start;
        size_t   uiCount = ro_String.size();

        if (uiPos + uiCount > size())
            return (size_t)-1;
        else
        {
            const T *czResult = ssearch((const T *)_M_start + uiPos, (const T *)_M_finish, czString, czString + uiCount, sequal_char());

            return czResult != _M_finish ? czResult - _M_start : (size_t)-1;
        }
    }
    void reserve(size_t uiSize);
    sbasic_string &append(const T *czFirst, const T *czLast);
    sbasic_string &append(size_t uiCount, T cChar);
    sbasic_string &append(const T *czString) { return append(czString, czString + schar_traits<T>::length(czString)); }
    sbasic_string &append(const sbasic_string &ro_String) { return append(ro_String.begin(), ro_String.end()); }
    sbasic_string &append(const sbasic_string &ro_String, size_t uiPos, size_t uiCount)
    {
        if (uiPos > ro_String.size())
            _M_throw_out_of_range();
        return append(ro_String.begin() + uiPos, ro_String.begin() + uiPos + FUN_0046E190(uiCount, ro_String.size() - uiPos));
    }
    void push_back(T cChar)
    {
        if (_M_finish + 1 == _M_end_of_storage)
            reserve(size() + smax(size(), (size_t)1));
        _M_construct_null(_M_finish + 1);
        schar_traits<T>::assign(*_M_finish, cChar);
        ++_M_finish;
    }
    sbasic_string &operator+=(const sbasic_string &ro_String) { return append(ro_String); }
    sbasic_string &operator+=(T cChar) { push_back(cChar); return *this; }
    sbasic_string &operator+=(const T *czString) { return append(czString); }
    static int _M_compare(const T *czFirst1, const T *czLast1, const T *czFirst2, const T *czLast2)
    {
        const int iSize1 = czLast1 - czFirst1;
        const int iSize2 = czLast2 - czFirst2;
        const int iResult = schar_traits<T>::compare(czFirst1, czFirst2, smin(iSize1, iSize2));

        return iResult != 0 ? iResult : (iSize1 < iSize2 ? -1 : (iSize1 > iSize2 ? 1 : 0));
    }
};

template <class T, class A> inline bool operator==(const sbasic_string<T, A> &ro_Left, const sbasic_string<T, A> &ro_Right)
{
    return ro_Left.size() == ro_Right.size() && schar_traits<T>::compare(ro_Left.data(), ro_Right.data(), ro_Left.size()) == 0;
}

template <class T, class A> inline bool operator>(const sbasic_string<T, A> &ro_Left, const sbasic_string<T, A> &ro_Right)
{
    return ro_Right < ro_Left;
}

template <class T, class A> inline bool operator<=(const sbasic_string<T, A> &ro_Left, const sbasic_string<T, A> &ro_Right)
{
    return !(ro_Right < ro_Left);
}

template <class T, class A> inline bool operator>=(const sbasic_string<T, A> &ro_Left, const sbasic_string<T, A> &ro_Right)
{
    return !(ro_Left < ro_Right);
}

template <class T, class A> inline bool operator!=(const sbasic_string<T, A> &ro_Left, const sbasic_string<T, A> &ro_Right)
{
    return !(ro_Left == ro_Right);
}

template <class T, class A> sbasic_string<T, A> &sbasic_string<T, A>::assign(const T *czFirst, const T *czLast)
{
    size_t uiSize = czLast - czFirst;

    if (uiSize <= size())
    {
        schar_traits<T>::copy(_M_start, czFirst, uiSize);
        erase(_M_start + uiSize, _M_finish);
    }
    else
    {
        schar_traits<T>::copy(_M_start, czFirst, size());
        append(czFirst + size(), czLast);
    }
    return *this;
}

inline char *_S_fill_n(char *czFirst, size_t uiCount, char cChar)
{
    for (; uiCount > 0; --uiCount, ++czFirst)
        *czFirst = cChar;
    return czFirst;
}

struct random_access_iterator_tag
{
};

template <class I, class O, class D> inline O __copy(I o_First, I o_Last, O o_Result, random_access_iterator_tag, D *)
{
    for (D i = o_Last - o_First; i > 0; --i)
    {
        *o_Result = *o_First;
        ++o_First;
        ++o_Result;
    }
    return o_Result;
}
template <class I, class D> inline void __distance(I o_First, I o_Last, D &ro_Count, random_access_iterator_tag) { ro_Count += o_Last - o_First; }
template <class I> inline random_access_iterator_tag __iterator_category(const I &) { return random_access_iterator_tag(); }
template <class I, class D> inline void distance(I o_First, I o_Last, D &ro_Count) { __distance(o_First, o_Last, ro_Count, __iterator_category(o_First)); }
struct __true_type
{
};

template <class I> inline void __destroy_aux(I, I, __true_type) {}
template <class I, class T> inline void __destroy(I o_First, I o_Last, T *) { __destroy_aux(o_First, o_Last, __true_type()); }
template <class T> inline T *__value_type(const T *) { return 0; }
template <class I> inline void destroy(I o_First, I o_Last) { __destroy(o_First, o_Last, __value_type(o_First)); }
template <class T> inline int *__distance_type(const T *) { return 0; }
template <class I, class O> inline O copy(I o_First, I o_Last, O o_Result) { return __copy(o_First, o_Last, o_Result, __iterator_category(o_First), __distance_type(o_First)); }
template <class T> inline T *_S_uninitialized_copy(const T *poFirst, const T *poLast, T *poResult) { return copy(poFirst, poLast, poResult); }

template <class T, class A> sbasic_string<T, A> &sbasic_string<T, A>::append(size_t uiCount, T cChar)
{
    if (uiCount > max_size() || size() > max_size() - uiCount)
        _M_throw_length_error();
    if (size() + uiCount > capacity())
        reserve(size() + smax(size(), uiCount));
    if (uiCount > 0)
    {
        _S_fill_n(_M_finish + 1, uiCount - 1, cChar);
        try
        {
            _M_construct_null(_M_finish + uiCount);
        }
        catch (...)
        {
            destroy(_M_finish + 1, _M_finish + uiCount);
            throw;
        }
        schar_traits<T>::assign(*_M_finish, cChar);
        _M_finish += uiCount;
    }
    return *this;
}

template <class T, class A> sbasic_string<T, A> &sbasic_string<T, A>::append(const T *czFirst, const T *czLast)
{
    if (czFirst != czLast)
    {
        const size_t uiOldSize = size();
        int uiCount = 0;

        distance(czFirst, czLast, uiCount);

        if (uiCount > max_size() || uiOldSize > max_size() - uiCount)
            _M_throw_length_error();
        if (uiOldSize + uiCount > capacity())
        {
            const size_t uiNew = uiOldSize + smax(uiOldSize, (size_t)uiCount) + 1;
            T           *p_oStart = _M_allocate(uiNew);
            T           *p_oFinish = p_oStart;

            try
            {
                p_oFinish = _S_uninitialized_copy((const T *)_M_start, (const T *)_M_finish, p_oStart);
                p_oFinish = _S_copy(czFirst, czLast, p_oFinish);
                _M_construct_null(p_oFinish);
            }
            catch (...)
            {
                destroy(p_oStart, p_oFinish);
                _M_deallocate(p_oStart, uiNew);
                throw;
            }
            destroy(_M_start, _M_finish + 1);
            _M_deallocate_block();
            _M_start = p_oStart;
            _M_finish = p_oFinish;
            _M_end_of_storage = p_oStart + uiNew;
        }
        else
        {
            const T *czNext = czFirst;

            ++czNext;
            _S_copy(czNext, czLast, _M_finish + 1);
            try
            {
                _M_construct_null(_M_finish + uiCount);
            }
            catch (...)
            {
                destroy(_M_finish + 1, _M_finish + uiCount);
                throw;
            }
            schar_traits<T>::assign(*_M_finish, *czFirst);
            _M_finish += uiCount;
        }
    }
    return *this;
}

template <class T, class A> void sbasic_string<T, A>::reserve(size_t uiSize)
{
    if (uiSize > max_size())
        _M_throw_length_error();

    size_t uiNew = smax(uiSize, size()) + 1;
    T     *p_oStart = _M_allocate(uiNew);
    T     *p_oFinish = p_oStart;

    try
    {
        p_oFinish = _S_uninitialized_copy((const T *)_M_start, (const T *)_M_finish, p_oStart);
        _M_construct_null(p_oFinish);
    }
    catch (...)
    {
        destroy(p_oStart, p_oFinish);
        _M_deallocate(p_oStart, uiNew);
        throw;
    }
    destroy(_M_start, _M_finish + 1);
    _M_deallocate_block();
    _M_start = p_oStart;
    _M_finish = p_oFinish;
    _M_end_of_storage = p_oStart + uiNew;
}

struct sstring : public sbasic_string<char, sallocator<char> >
{
    typedef sbasic_string<char, sallocator<char> > Base;
    sstring(void) {}
    sstring(const char *czString) : Base(czString) {}
    sstring(const Base &ro_String) : Base(ro_String) {}
    sstring(const sstring &ro_String) : Base(ro_String) {}
    sstring &operator=(const char *czString) { Base::operator=(czString); return *this; }
    sstring &operator=(const sstring &ro_String) { Base::operator=(ro_String); return *this; }
};

struct CUnknown0047E990
{
    CUnknown0047E990(void) {}
    CUnknown0047E990(const char *szName) : m_oText(szName) {}
    CUnknown0047E990(const sstring &ro_Name) : m_oText(ro_Name) {}
    sstring m_oText;
};

inline sstring operator+(const sstring &ro_Left, const sstring &ro_Right)
{
    sstring o_Result(ro_Left);

    o_Result.append(ro_Right);
    return o_Result;
}
}

#endif
