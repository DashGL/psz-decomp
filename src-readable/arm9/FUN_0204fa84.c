// FUN_0204fa84 - readable. matched: src/arm9/FUN_0204fa84.c
/* Stop any active combo audio track and release both Mag render nodes. */
#include <psz_stage_v3.h>

MagHolderV3 *MagHolder_Dtor(MagHolderV3 *holder)
{
    STAGE_V3_ASSIGN_VTABLE(holder->vtable, g_MagHolderVtableV3);
    if (holder->audio_handle >= 0)
        AudioMgr_StopTrackV3(holder->audio_handle, holder->owner_id);
    AuraFxMgr_RemoveAndRelease(AuraFxMgr_GetInstanceV3(), holder->primary_render);
    AuraFxMgr_RemoveAndRelease(AuraFxMgr_GetInstanceV3(), holder->secondary_render);
    holder->primary_render = 0;
    holder->secondary_render = 0;
    return holder;
}
