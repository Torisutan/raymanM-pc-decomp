#ifndef SND_SNDSINGLEINST_HPP
#define SND_SNDSINGLEINST_HPP

#include <windows.h>
#include "SND/sstring.hpp"

namespace usnd
{
template <class T> struct TSingleInst
{
    static T &fs_roGetLocal(void);
    static T &FUN_00470FB0(const char *sz_Name);
};

template <class T> inline T &TSingleInst<T>::fs_roGetLocal(void)
{
    static T o_Inst;

    return o_Inst;
}

template <class T> T &TSingleInst<T>::FUN_00470FB0(const char *sz_Name)
{
    HMODULE hModule = GetModuleHandle(0);
    sstring o_Name("fs_roGetSingleInst");

    o_Name += sz_Name;

    T &(*fn_roGet)(void) = (T &(*)(void))GetProcAddress(hModule, o_Name.c_str());

    if (fn_roGet)
        return fn_roGet();
    return fs_roGetLocal();
}
}

#define SND_M_SingleInst(T) \
extern "C" __declspec(dllexport) T &fs_roGetSingleInst##T(void) \
{ \
    return usnd::TSingleInst<T>::fs_roGetLocal(); \
}

#define SND_M_LookupSingleInst(T) usnd::TSingleInst<T>::FUN_00470FB0(#T)

#endif
