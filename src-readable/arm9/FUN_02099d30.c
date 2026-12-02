// FUN_02099d30 - readable. matched: src/arm9/FUN_02099d30.c
/* Copy the leading word of the NpcDataMgr entry resolved for the given owner, kind, and selection. */
#include <psz_net_ext.h>

void NpcDataMgr_CopyEntryWord(u32 *out_word, u32 owner_key, s32 kind_idx, s32 select_idx)
{
    *out_word = *NpcDataMgr_ResolveEntryPtr(owner_key, kind_idx, select_idx);
}
