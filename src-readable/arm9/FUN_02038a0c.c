// FUN_02038a0c - readable. matched: src/arm9/FUN_02038a0c.c
/* Copy a player profile initializer block into a profile object, install its vtable, and store slot ID. */
#include <psz_stage_v4.h>

PlayerProfileObjV4 *PlayerProfileObj_CopyInit(PlayerProfileObjV4 *dst, const PlayerProfileInitSrcV4 *src, u32 slot_id)
{
    STAGE_V4_ASSIGN_VTABLE(dst->vtable, g_PlayerProfileVtableV4);
    PSZ_Str16_CopyV4(dst->str_a, src->str_a);
    PSZ_Str16_CopyV4(dst->str_b, src->str_b);
    dst->tag0 = src->tag0;
    dst->tag1 = src->tag1;
    dst->tag2 = src->tag2;
    dst->tag3 = src->tag3;
    dst->meta8 = src->meta8;
    dst->stats56 = src->stats56;
    dst->owner_slot = slot_id;
    return dst;
}
