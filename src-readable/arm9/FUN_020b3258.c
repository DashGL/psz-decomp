// FUN_020b3258 - readable. matched: src/arm9/FUN_020b3258.c
/* Tick the Mag follower manager, tracking local player movement transitions and updating each active follower. */
#include "psz_game_v10.h"

void MagFollowerMgr_Update(G10MagFollowerMgr *mgr)
{
    VecFx32 cur_pos, cur_pos2, other_pos;
    VecFx32 copy_pos, zero_pos, zero_pos2;

    switch (mgr->state) {
    case 0:
        if (mgr->followers) {
            if (G10_LOCAL_PLAYER_MAG()) {
                int dz, dy, dx, started, idx;
                cur_pos = G10_LOCAL_PLAYER_MAG()->pos;
                mgr->prev_pos = mgr->pos;
                copy_pos.x = cur_pos.x;
                copy_pos.y = cur_pos.y;
                copy_pos.z = cur_pos.z;
                mgr->pos = copy_pos;
                dz = mgr->pos.z - mgr->prev_pos.z;
                dy = mgr->pos.y - mgr->prev_pos.y;
                dx = mgr->pos.x - mgr->prev_pos.x;
                mgr->prev_dist = mgr->dist;
                mgr->dist = G10_FX_MUL_ROUND(dz, dz) + (G10_FX_MUL_ROUND(dx, dx) + G10_FX_MUL_ROUND(dy, dy));
                started = 0;
                if (mgr->dist && !mgr->prev_dist)
                    started = 1;
                for (idx = 0; idx < mgr->count; idx++)
                    MagFollower_Update(&mgr->followers[idx], &mgr->pos, started);
                if (started) {
                    mgr->state = 1;
                    mgr->timer = 0;
                }
            } else {
                int idx;
                for (idx = 0; idx < mgr->count; idx++) {
                    zero_pos.x = 0;
                    zero_pos.y = 0;
                    zero_pos.z = 0;
                    MagFollower_Update(&mgr->followers[idx], &zero_pos, 0);
                }
            }
        }
        break;
    case 1:
        if (mgr->followers) {
            if (G10_LOCAL_PLAYER_MAG()) {
                int idx;
                cur_pos2 = G10_LOCAL_PLAYER_MAG()->pos;
                other_pos.x = cur_pos2.x;
                other_pos.y = cur_pos2.y;
                other_pos.z = cur_pos2.z;
                for (idx = 0; idx < mgr->count; idx++)
                    MagFollower_Update(&mgr->followers[idx], &other_pos, 0);
            } else {
                int idx;
                for (idx = 0; idx < mgr->count; idx++) {
                    zero_pos2.x = 0;
                    zero_pos2.y = 0;
                    zero_pos2.z = 0;
                    MagFollower_Update(&mgr->followers[idx], &zero_pos2, 0);
                }
            }
        }
        mgr->timer++;
        if (mgr->timer >= G10_FOLLOWER_COOLDOWN_FRAMES)
            mgr->state = 0;
        break;
    }
}
