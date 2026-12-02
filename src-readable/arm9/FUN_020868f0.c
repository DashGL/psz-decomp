// FUN_020868f0 - readable. matched: src/arm9/FUN_020868f0.c
/* Return the party slot index [0, 3] closest to origin_pos, or -1 if none are active. */
#include <psz_save.h>

s32 PartyMgr_FindNearestMember(const VecFx32 *origin_pos)
{
    s32 nearest_idx = PARTY_MEMBER_NONE;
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
            if (nearest_idx == PARTY_MEMBER_NONE || PSZ_CMP_GT(best_dist, dist)) {
                best_dist = dist;
                nearest_idx = member_idx;
            }
        }
    }
    return nearest_idx;
}
