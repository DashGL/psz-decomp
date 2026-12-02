// FUN_0204fabc - readable. matched: src/arm9/FUN_0204fabc.c
/* Stop any active combo audio track, release both Mag render nodes, and free the holder. */
#include <psz_stage_v3.h>

MagHolderV3 *MagHolder_Delete(MagHolderV3 *holder)
{
    STAGE_V3_ASSIGN_VTABLE(holder->vtable, g_MagHolderVtableV3);
    if (holder->audio_handle >= 0)
        AudioMgr_StopTrackV3(holder->audio_handle, holder->owner_id);
    AuraFxMgr_RemoveAndRelease(AuraFxMgr_GetInstanceV3(), holder->primary_render);
    AuraFxMgr_RemoveAndRelease(AuraFxMgr_GetInstanceV3(), holder->secondary_render);
    holder->primary_render = 0;
    holder->secondary_render = 0;
    psz_delete(holder);
    return holder;
}
