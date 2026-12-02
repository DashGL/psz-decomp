// FUN_020833ac - readable. matched: src/arm9/FUN_020833ac.c
/* Roll a bounded branch length (0, 1, or 2) weighted by remaining branch and main quotas. */
#include <psz_gameplay_v5.h>

u32 RoomGen_RollBranchLength(RoomGenState *gen, s32 remaining_rooms)
{
    u32 branch_rem = gen->branch_quota;
    u32 total_rem = gen->main_quota + branch_rem;
    s32 take_branch;

    if (!total_rem)
        take_branch = 0;
    else {
        u32 roll_val = QuestRng_NextRange(QuestRng_GetInstance(), total_rem);
        branch_rem = gen->branch_quota;
        take_branch = (branch_rem > roll_val);
    }
    if (take_branch) {
        if (GP5_AS_S32(branch_rem * 2) >= remaining_rooms) {
            if (branch_rem > 2)
                branch_rem = 2;
        } else if (branch_rem >= 2) {
            if (QuestRng_NextRange(QuestRng_GetInstance(), 100) < 30)
                branch_rem = 2;
            else
                branch_rem = 1;
        } else
            branch_rem = 1;
    } else
        branch_rem = 0;
    return branch_rem;
}
