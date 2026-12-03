// FUN_020e05a0 - readable. matched: src/arm9/FUN_020e05a0.c
/* Register the DWC memory allocation and deallocation callback functions. */
#include "psz_upper_v1.h"

void DwcMem_SetFunctions(u32 alloc_fn, u32 free_fn)
{
    DwcMemFuncPair *funcs = &g_DwcMemFuncs;
    funcs->alloc_fn = alloc_fn;
    funcs->free_fn = free_fn;
}
