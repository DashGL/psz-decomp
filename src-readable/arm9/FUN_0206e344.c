// FUN_0206e344 - readable. matched: src/arm9/FUN_0206e344.c
/* Update all 8 stage boss slots, refreshing or clearing their minimap radar icons, and return 1 if any slot is live. */
#include "psz_game_v8.h"

int StageBossMgr_UpdateRadar(G8StageBossRadarMgr *mgr)
{
    int has_live = 0;
    G8StageBossEntry **slot_ptr = mgr->pool->slots;
    int slot_idx;
    for (slot_idx = 0; slot_idx < G8_STAGE_BOSS_SLOTS; slot_idx++, slot_ptr++) {
        G8StageBossEntry *boss = *slot_ptr;
        if (boss) {
            if (G8_ENUM_BOOL(boss->status_flags & G8_BOSS_FLAG_DEAD) == 0) {
                G8StageBoss_UpdateBody(boss);
                if (G8_ENUM_BOOL(boss->radar_flags & G8_BOSS_FLAG_RADAR_VISIBLE) == 1) {
                    VecFx32 *boss_pos = &boss->pos;
                    u32 pos_x = boss_pos->x;
                    u32 pos_z = boss_pos->z;
                    int icon_kind;
                    if (G8_ENUM_BOOL(boss->boss_kind == G8_BOSS_KIND_SUBBOSS) == 1) {
                        if (G8StageBoss_IsAlerted(boss) == 1)
                            icon_kind = 3;
                        else
                            icon_kind = 1;
                    } else {
                        if (G8StageBoss_IsAlerted(boss) == 1)
                            icon_kind = 2;
                        else
                            icon_kind = 0;
                    }
                    G8BossHudOv4_SetRadarIcon(G8BossHudOv4_GetInstance(), pos_x, pos_z, slot_idx, icon_kind);
                } else
                    G8BossHudOv4_ClearSlot(G8BossHudOv4_GetInstance(), slot_idx);
            }
            has_live = 1;
        }
    }
    return has_live;
}
