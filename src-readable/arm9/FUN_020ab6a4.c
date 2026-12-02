// FUN_020ab6a4 - readable. matched: src/arm9/FUN_020ab6a4.c
/* Clear and initialize all seven boss tentacle segment entries, attach handles, and mark root vs child flags. */
#include <psz_ui_v6.h>

void BossTentacle_InitSegments(BossTentacleOwner *owner)
{
    s32 seg_idx;

    for (seg_idx = 0; seg_idx < BOSS_TENTACLE_SEG_COUNT; seg_idx++) {
        owner->handles[seg_idx] = 0;
        owner->flags[seg_idx] = 0;
    }
    for (seg_idx = 0; seg_idx < BOSS_TENTACLE_SEG_COUNT; seg_idx++) {
        s32 zero_pos[3];
        zero_pos[0] = 0;
        zero_pos[1] = 0;
        zero_pos[2] = 0;
        UiV6_ActorTransformSetOffset(&owner->entries[seg_idx], zero_pos);
        owner->entries[seg_idx].seg_param = BOSS_TENTACLE_SEG_PARAM;
        owner->handles[seg_idx] = UiV6_BossSegAttachHandle(&owner->entries[seg_idx], 2, 0);
        owner->flags[seg_idx] = 0;
        if (owner->handles[seg_idx]) {
            UiV6_BossSegActivate(owner->handles[seg_idx]);
            if (seg_idx == 0)
                owner->handles[seg_idx]->sub_flag = 0;
            else
                owner->handles[seg_idx]->sub_flag = 1;
        }
    }
}
