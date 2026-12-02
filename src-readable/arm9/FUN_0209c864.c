// FUN_0209c864 - readable. matched: src/arm9/FUN_0209c864.c
/* Filter out special category-5 dialogue entries when both sub_flag and entry flags are 0. */
#include <psz_world_fx.h>

s32 NpcDialogueFilter_AllowEntry(void *unused_ctx, NpcDialogueEntryInfo *entry_info, NpcDialogueCond *cond)
{
    NpcDialogueCondBody *cond_body = &cond->body;

    if (cond_body->category == NPC_DIALOGUE_FILTER_CAT_SPECIAL
        && !cond_body->sub_flag && !entry_info->flags)
        return 0;
    return 1;
}
