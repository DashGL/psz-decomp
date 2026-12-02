// FUN_020b701c - readable. matched: src/arm9/FUN_020b701c.c
/* Convert a technique ID into an element slot (0..4), or -1 if out of range. */
#include <psz_engine_v2.h>

s32 TechKind_ToElementSlot(void *ctx, s32 tech_kind)
{
    s32 slot_num = (tech_kind - TECH_KIND_BASE_ID) / 2;

    if (slot_num < 0 || slot_num >= TECH_KIND_ELEMENT_SLOTS)
        return TECH_GROUP_NONE;
    return slot_num;
}
