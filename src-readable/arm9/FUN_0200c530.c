// FUN_0200c530 - readable. matched: src/arm9/FUN_0200c530.c
/* Optionally invoke the array element destructor helper and release the offset backing block. */
#include "psz_arm9_final_a.h"

u32 FaNode_DestroyAndFree(u32 elem_base, u32 dtor_fn, u32 header_offset, u32 run_dtor)
{
    if (!elem_base)
        return elem_base;
    if (run_dtor)
        FaNode_ReleaseElements(elem_base, FA_U32_AT(elem_base, -4), dtor_fn);
    return FaNode_FreeBlock(elem_base - header_offset);
}
