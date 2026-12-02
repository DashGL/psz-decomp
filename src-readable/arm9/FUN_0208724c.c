// FUN_0208724c - readable. matched: src/arm9/FUN_0208724c.c
/* Return the address of the extra save block embedded at SaveMgr + 0xdb0. */
#include <psz_save.h>

u32 *SaveMgr_GetExtraBlock(SaveMgr *mgr)
{
    return mgr->extra_block;
}
