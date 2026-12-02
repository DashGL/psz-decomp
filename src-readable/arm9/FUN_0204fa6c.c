// FUN_0204fa6c - readable. matched: src/arm9/FUN_0204fa6c.c
/* Construct a Mag render holder with sentinel owner ID and cleared render handles. */
#include <psz_stage_v3.h>

MagHolderV3 *MagHolder_Ctor(MagHolderV3 *holder)
{
    STAGE_V3_ASSIGN_VTABLE(holder->vtable, g_MagHolderVtableV3);
    holder->primary_render = 0;
    holder->secondary_render = 0;
    holder->owner_id = STAGE_V3_SENTINEL_NONE;
    holder->audio_started = 0;
    holder->audio_handle = 0;
    return holder;
}
