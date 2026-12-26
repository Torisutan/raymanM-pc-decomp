#ifndef SND_STLALLOC_HPP
#define SND_STLALLOC_HPP

#include <stdio.h>
#include <stdlib.h>

extern "C"
{
__declspec(dllimport) long __stdcall InterlockedExchange(long *__p, long __q);
__declspec(dllimport) void __stdcall Sleep(unsigned long __ms);
}

#ifdef _DLL
#define __NODE_ALLOCATOR_THREADS true
#else
#define __NODE_ALLOCATOR_THREADS false
#endif

namespace _STL
{
inline unsigned long _Atomic_swap(volatile unsigned long *__p, unsigned long __q)
{
    return (unsigned long)InterlockedExchange((long *)__p, (long)__q);
}

template <int __inst> struct _STL_mutex_spin
{
    enum { __low_max = 30, __high_max = 1000 };
    static unsigned __max;
    static unsigned __last;
    static void _S_nsec_sleep(int __log_nsec)
    {
        if (__log_nsec <= 20)
            Sleep(0);
        else
            Sleep(1 << (__log_nsec - 20));
    }
};

template <int __inst> unsigned _STL_mutex_spin<__inst>::__max = _STL_mutex_spin<__inst>::__low_max;
template <int __inst> unsigned _STL_mutex_spin<__inst>::__last = 0;

struct _STL_mutex_base
{
    volatile unsigned long _M_lock;
#ifdef _DLL
    void _M_acquire_lock()
    {
        volatile unsigned long *__lock = &_M_lock;

        if (_Atomic_swap(__lock, 1))
        {
            unsigned __my_spin_max = _STL_mutex_spin<0>::__max;
            unsigned __my_last_spins = _STL_mutex_spin<0>::__last;
            volatile unsigned __junk = 17;
            unsigned __i;

            for (__i = 0; __i < __my_spin_max; __i++)
            {
                if (__i < __my_last_spins / 2 || *__lock)
                {
                    __junk *= __junk;
                    __junk *= __junk;
                    __junk *= __junk;
                    __junk *= __junk;
                }
                else
                {
                    if (!_Atomic_swap(__lock, 1))
                    {
                        _STL_mutex_spin<0>::__last = __i;
                        _STL_mutex_spin<0>::__max = _STL_mutex_spin<0>::__high_max;
                        return;
                    }
                }
            }
            _STL_mutex_spin<0>::__max = _STL_mutex_spin<0>::__low_max;
            for (__i = 0;; ++__i)
            {
                int __log_nsec = __i + 6;

                if (__log_nsec > 27)
                    __log_nsec = 27;
                if (!_Atomic_swap(__lock, 1))
                    return;
                _STL_mutex_spin<0>::_S_nsec_sleep(__log_nsec);
            }
        }
    }
    void _M_release_lock()
    {
        volatile unsigned long *__lock = &_M_lock;

        *__lock = 0;
    }
#else
    void _M_acquire_lock() {}
    void _M_release_lock() {}
#endif
};

typedef void (__cdecl *__oom_handler_type)();

template <int __inst> class __malloc_alloc
{
public:
    static void *allocate(size_t __n)
    {
        void *__result = malloc(__n);

        if (0 == __result)
            __result = _S_oom_malloc(__n);
        return __result;
    }
    static void deallocate(void *__p, size_t) { free((char *)__p); }

private:
    static void *_S_oom_malloc(size_t __n);
    static __oom_handler_type __oom_handler;
};

template <int __inst> __oom_handler_type __malloc_alloc<__inst>::__oom_handler = 0;

template <int __inst> void *__malloc_alloc<__inst>::_S_oom_malloc(size_t __n)
{
    __oom_handler_type __my_malloc_handler;
    void *__result;

    for (;;)
    {
        __my_malloc_handler = __oom_handler;
        if (0 == __my_malloc_handler)
        {
            fprintf(stderr, "out of memory\n");
            exit(1);
        }
        (*__my_malloc_handler)();
        __result = malloc(__n);
        if (__result)
            return __result;
    }
}

typedef __malloc_alloc<0> malloc_alloc;

struct _Node_alloc_obj
{
    _Node_alloc_obj *_M_free_list_link;
};

template <bool __threads, int __inst> class _Node_Alloc_Lock
{
public:
    _Node_Alloc_Lock()
    {
        if (__threads)
            _S_lock._M_acquire_lock();
    }
    ~_Node_Alloc_Lock()
    {
        if (__threads)
            _S_lock._M_release_lock();
    }
    static _STL_mutex_base _S_lock;
};

template <bool __threads, int __inst> _STL_mutex_base _Node_Alloc_Lock<__threads, __inst>::_S_lock = { 0 };

template <bool __threads, int __inst> class __node_alloc
{
    enum { _ALIGN = 8, _MAX_BYTES = 128, _NFREELISTS = 16 };
    typedef _Node_alloc_obj _Obj;
    typedef _Node_Alloc_Lock<__threads, __inst> _Lock;

    static size_t _S_round_up(size_t __bytes) { return (__bytes + (size_t)_ALIGN - 1) & ~((size_t)_ALIGN - 1); }
    static size_t _S_freelist_index(size_t __bytes) { return (__bytes + (size_t)_ALIGN - 1) / (size_t)_ALIGN - 1; }
    static void *_S_refill(size_t __n);
    static char *_S_chunk_alloc(size_t __size, int &__nobjs);

    static _Obj *volatile _S_free_list[_NFREELISTS];
    static char *_S_start_free;
    static char *_S_end_free;
    static size_t _S_heap_size;

public:
    static void *allocate(size_t __n)
    {
        void *__r;

        if (__n > (size_t)_MAX_BYTES)
            __r = malloc_alloc::allocate(__n);
        else
        {
            _Obj *volatile *__my_free_list = _S_free_list + _S_freelist_index(__n);
            _Lock __lock_instance;
            _Obj *__result = *__my_free_list;

            if (__result == 0)
                __r = _S_refill(_S_round_up(__n));
            else
            {
                *__my_free_list = __result->_M_free_list_link;
                __r = __result;
            }
        }
        return __r;
    }
    static void deallocate(void *__p, size_t __n)
    {
        if (__n > (size_t)_MAX_BYTES)
            malloc_alloc::deallocate(__p, __n);
        else
        {
            _Obj *volatile *__my_free_list = _S_free_list + _S_freelist_index(__n);
            _Obj *__q = (_Obj *)__p;
            _Lock __lock_instance;

            __q->_M_free_list_link = *__my_free_list;
            *__my_free_list = __q;
        }
    }
};

template <bool __threads, int __inst> _Node_alloc_obj *volatile __node_alloc<__threads, __inst>::_S_free_list[__node_alloc<__threads, __inst>::_NFREELISTS] = { 0 };
template <bool __threads, int __inst> char *__node_alloc<__threads, __inst>::_S_start_free = 0;
template <bool __threads, int __inst> char *__node_alloc<__threads, __inst>::_S_end_free = 0;
template <bool __threads, int __inst> size_t __node_alloc<__threads, __inst>::_S_heap_size = 0;

template <bool __threads, int __inst> char *__node_alloc<__threads, __inst>::_S_chunk_alloc(size_t __size, int &__nobjs)
{
    char *__result;
    size_t __total_bytes = __size * __nobjs;
    size_t __bytes_left = _S_end_free - _S_start_free;

    if (__bytes_left >= __total_bytes)
    {
        __result = _S_start_free;
        _S_start_free += __total_bytes;
        return __result;
    }
    else if (__bytes_left >= __size)
    {
        __nobjs = (int)(__bytes_left / __size);
        __total_bytes = __size * __nobjs;
        __result = _S_start_free;
        _S_start_free += __total_bytes;
        return __result;
    }
    else
    {
        size_t __bytes_to_get = 2 * __total_bytes + _S_round_up(_S_heap_size >> 4);

        if (__bytes_left > 0)
        {
            _Obj *volatile *__my_free_list = _S_free_list + _S_freelist_index(__bytes_left);

            ((_Obj *)_S_start_free)->_M_free_list_link = *__my_free_list;
            *__my_free_list = (_Obj *)_S_start_free;
        }
        _S_start_free = (char *)malloc(__bytes_to_get);
        if (0 == _S_start_free)
        {
            size_t __i;
            _Obj *volatile *__my_free_list;
            _Obj *__p;

            for (__i = __size; __i <= (size_t)_MAX_BYTES; __i += (size_t)_ALIGN)
            {
                __my_free_list = _S_free_list + _S_freelist_index(__i);
                __p = *__my_free_list;
                if (0 != __p)
                {
                    *__my_free_list = __p->_M_free_list_link;
                    _S_start_free = (char *)__p;
                    _S_end_free = _S_start_free + __i;
                    return _S_chunk_alloc(__size, __nobjs);
                }
            }
            _S_end_free = 0;
            _S_start_free = (char *)malloc_alloc::allocate(__bytes_to_get);
        }
        _S_heap_size += __bytes_to_get;
        _S_end_free = _S_start_free + __bytes_to_get;
        return _S_chunk_alloc(__size, __nobjs);
    }
}

template <bool __threads, int __inst> void *__node_alloc<__threads, __inst>::_S_refill(size_t __n)
{
    int __nobjs = 20;
    char *__chunk = _S_chunk_alloc(__n, __nobjs);
    _Obj *volatile *__my_free_list;
    _Obj *__result;
    _Obj *__current_obj;
    _Obj *__next_obj;
    int __i;

    if (1 == __nobjs)
        return __chunk;
    __my_free_list = _S_free_list + _S_freelist_index(__n);
    __result = (_Obj *)__chunk;
    *__my_free_list = __next_obj = (_Obj *)(__chunk + __n);
    for (__i = 1;; __i++)
    {
        __current_obj = __next_obj;
        __next_obj = (_Obj *)((char *)__next_obj + __n);
        if (__nobjs - 1 == __i)
        {
            __current_obj->_M_free_list_link = 0;
            break;
        }
        else
            __current_obj->_M_free_list_link = __next_obj;
    }
    return __result;
}

typedef __node_alloc<__NODE_ALLOCATOR_THREADS, 0> _Node_alloc;
}

#endif
