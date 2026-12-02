// FUN_0208ed04 - readable. matched: src/arm9/FUN_0208ed04.c
/* Build the linked switch key from a StageDoor's kind tag and resolve its state record. */
#include <psz_net.h>

extern void *g_StageSubMgr;

u8 *StageDoor_ResolveLinkedState(StageDoor *door)
{
    s8 own_key[4];
    s8 linked_key[4];
    s32 mapped_tag = StageSwitch_GetMappedTag(door->desc->kind_id);

    StageObj_GetKey(own_key, door);
    StageKey_Copy(linked_key, own_key);
    linked_key[3] = mapped_tag;
    return StageSubMgr_FindState(g_StageSubMgr, linked_key);
}
