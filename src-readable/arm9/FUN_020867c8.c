// FUN_020867c8 - readable. matched: src/arm9/FUN_020867c8.c
/* Compute the 3D distance between two party members' positions into out_dist. */
#include <psz_save.h>

s32 PartyMgr_GetMemberDistance(fx32 *out_dist, s32 member_a, s32 member_b)
{
    VecFx32 pos_a, pos_b;
    VecFx32 delta;
    fx32 dist;

    if (PartyMgr_GetMemberPos(member_a, &pos_a) && PartyMgr_GetMemberPos(member_b, &pos_b)) {
        Vec3_Sub(&delta, &pos_a, &pos_b);
        Vec3_Length(&dist, &delta);
        *out_dist = PSZ_READ_STACK_FX32(dist);
        return 1;
    }
    return 0;
}
