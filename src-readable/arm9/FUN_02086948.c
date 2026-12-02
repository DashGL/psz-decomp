// FUN_02086948 - readable. matched: src/arm9/FUN_02086948.c
/* Return the party slot index [0, 3] farthest from origin_pos, or -1 if none are active. */
#include <psz_save.h>

s32 PartyMgr_FindFarthestMember(const VecFx32 *origin_pos)
{
    s32 farthest_idx = PARTY_MEMBER_NONE;
    fx32 best_dist;
    s32 member_idx;

    for (member_idx = 0; member_idx <= PARTY_SLOT_COUNT - 1; member_idx++) {
        PartyActor *actor = PartyMgr_GetMemberActor(member_idx);

        if (actor) {
            VecFx32 member_pos;
            VecFx32 delta;
            fx32 dist;

            vec3_copy(&member_pos, &actor->pos);
            Vec3_Sub(&delta, &member_pos, origin_pos);
            Vec3_Length(&dist, &delta);
            if (farthest_idx == PARTY_MEMBER_NONE || PSZ_CMP_LT(best_dist, dist)) {
                best_dist = dist;
                farthest_idx = member_idx;
            }
        }
    }
    return farthest_idx;
}
