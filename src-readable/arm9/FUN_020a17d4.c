// FUN_020a17d4 - readable. matched: src/arm9/FUN_020a17d4.c
/* Tick all linked stage effects in a group and release their handles after a 90-frame retirement fade. */
#include <psz_ui_v6.h>

void StageEffectGroup_TickAndRetire(StageEffectGroupObj *group)
{
    s32 slot_idx;

    if (group->active_param) {
        if (group->group_flags & STAGE_FX_GROUP_RETIRE_FLAG) {
            for (slot_idx = 0; slot_idx < group->item_count; slot_idx++) {
                UiV6_StageFxSlotFadeOut(&group->items[slot_idx], 0);
                UiV6_StageFxSlotApply(&group->items[slot_idx]);
            }
            ++group->retire_timer;
            if (group->retire_timer > STAGE_FX_GROUP_RETIRE_FRAMES) {
                group->active_param = 0;
                for (slot_idx = 0; slot_idx < group->item_count; slot_idx++) {
                    void *fx_handle = group->items[slot_idx].effect_handle;
                    if (fx_handle)
                        UiV6_StageFxReleaseHandle(fx_handle);
                }
            }
        } else {
            for (slot_idx = 0; slot_idx < group->item_count; slot_idx++) {
                UiV6_StageFxSlotUpdate(&group->items[slot_idx], 0, group->active_param);
                UiV6_StageFxSlotApply(&group->items[slot_idx]);
            }
        }
    }
    UiV6_StageObjBaseUpdate(group);
}
