// FUN_0204e738 - readable. matched: src/arm9/FUN_0204e738.c
/* Test whether two actors (players, NPCs, or enemies) share the same zone instance and lie within the given XZ radius. */
#include "psz_game_v9.h"

s32 Party_CheckActorsInRange(s32 source_id, s32 target_id, u32 radius)
{
    s32 in_range = 0;
    if (source_id == target_id)
        in_range = 1;
    else {
        s32 have_src = 0, have_dst;
        VecFx32 src_pos, temp_src, dst_pos, temp_dst, copy_src, copy_dst;
        u32 zone_src, zone_dst;
        G9ZoneId_Init(&zone_src);
        G9ZoneId_Clear(&zone_src);
        src_pos.x = 0;
        src_pos.y = 0;
        src_pos.z = 0;
        if (G9Actor_IsPlayerOrNpc(source_id)) {
            G9TargetPlayerObj *actor = G9_AS_TARGET_PLAYER(G9Actor_FindById(G9_AS_U32(source_id)));
            if (actor) {
                temp_src = actor->pos;
                copy_src.x = temp_src.x;
                copy_src.y = temp_src.y;
                copy_src.z = temp_src.z;
                src_pos = copy_src;
                {
                    void *zone_ptr = G9Actor_GetZoneId(source_id);
                    if (zone_ptr)
                        G9ZoneId_Copy(&zone_src, zone_ptr);
                }
                have_src = 1;
            }
        } else if (G9Actor_IsEnemy(source_id))
            have_src = G9Enemy_GetWorldPos(&src_pos, source_id, 0);
        have_dst = 0;
        G9ZoneId_Init(&zone_dst);
        G9ZoneId_Clear(&zone_dst);
        dst_pos.x = 0;
        dst_pos.y = 0;
        dst_pos.z = 0;
        if (G9Actor_IsPlayerOrNpc(target_id)) {
            G9TargetPlayerObj *actor = G9_AS_TARGET_PLAYER(G9Actor_FindById(G9_AS_U32(target_id)));
            if (actor) {
                temp_dst = actor->pos;
                copy_dst.x = temp_dst.x;
                copy_dst.y = temp_dst.y;
                copy_dst.z = temp_dst.z;
                dst_pos = copy_dst;
                if (G9ZoneId_IsValid(&zone_src)) {
                    void *zone_ptr = G9Actor_GetZoneId(target_id);
                    if (zone_ptr)
                        G9ZoneId_Copy(&zone_dst, zone_ptr);
                }
                have_dst = 1;
            }
        } else if (G9Actor_IsEnemy(target_id)) {
            G9ZoneId_Clear(&zone_src);
            have_dst = G9Enemy_GetWorldPos(&dst_pos, target_id, 0);
        }
        if (have_src && have_dst) {
            if (G9ZoneId_Equals(&zone_src, &zone_dst)
                || (!G9ZoneId_IsValid(&zone_src) && !G9ZoneId_IsValid(&zone_dst)))
                in_range = G9Geom_WithinRadiusXZ(&src_pos, &dst_pos, radius);
        }
    }
    return in_range;
}
