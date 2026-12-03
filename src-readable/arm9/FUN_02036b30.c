// FUN_02036b30 - readable. matched: src/arm9/FUN_02036b30.c
/* Compute scaled playback rates for all active animation track entries and apply them to enabled model channels. */
#include "psz_game_v9.h"

static inline s32 g9_slot_uses_alt_delta(const G9AnimModelSlot *slot)
{
    return !!(slot->flags & G9_ANIM_TABLE_FLAG_ALT);
}

void AnimTrackSys_UpdateSpeeds(G9AnimTrackSystem *sys)
{
    s32 entry_idx;
    for (entry_idx = 0; entry_idx < sys->entry_count; entry_idx++) {
        G9AnimTrackEntry *entry = &sys->entries[entry_idx];
        s32 slot_idx = entry->table_idx;
        if (slot_idx >= 0) {
            G9AnimRateOwner *owner = entry->owner;
            if (owner) {
                s32 sub_idx = entry->sub_idx;
                if (sub_idx >= 0 && owner->count > sub_idx) {
                    G9AnimModelSlot *slot = &sys->slots[slot_idx];
                    void *model_obj = slot->model_obj;
                    G9AnimRateRecord *rec = &owner->records[sub_idx];
                    s32 speed_val;
                    s32 enabled[G9_ANIM_CHANNEL_COUNT];
                    s32 ch_idx;
                    if (G9_SELECT_NZ(g9_slot_uses_alt_delta(slot)))
                        speed_val = g9_fx_mul(G9AnimSys_GetAltDelta(sys), rec->rate);
                    else
                        speed_val = g9_fx_mul(G9AnimSys_GetBaseDelta(sys), rec->rate);
                    speed_val = g9_fx_mul(speed_val, entry->speed_scale);
                    if (entry->flags & G9_ANIM_ENTRY_FLAG_UNITY)
                        speed_val = FX32_ONE;
                    enabled[0] = rec->channels[0];
                    enabled[1] = rec->channels[1];
                    enabled[2] = rec->channels[2];
                    enabled[3] = rec->channels[3];
                    enabled[4] = rec->channels[4];
                    for (ch_idx = 0; ch_idx < G9_ANIM_CHANNEL_COUNT; ch_idx++)
                        if (enabled[ch_idx] >= 0)
                            G9Model_SetAnimSpeed(model_obj, ch_idx, speed_val);
                }
            }
        }
    }
}
