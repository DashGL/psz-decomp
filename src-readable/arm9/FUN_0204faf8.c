// FUN_0204faf8 - readable. matched: src/arm9/FUN_0204faf8.c
/* Start the combo audio track for a Mag holder once when a combo effect is resolved. */
#include <psz_stage_v3.h>

void MagHolder_TriggerComboAudio(MagHolderV3 *holder)
{
    if (!holder->audio_started) {
        s32 combo_id = CombatWeapon_LookupComboFxV3(holder->owner_id, holder->item_entry);
        if (combo_id >= 0) {
            u32 owner_id = holder->owner_id;
            holder->audio_handle = AudioMgr_AllocTrackV3(owner_id);
            AudioMgr_StartTrackV3(owner_id);
            AudioMgr_SetTrackParamV3(combo_id, owner_id);
            holder->audio_started = 1;
        }
    }
}
